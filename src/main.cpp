#include <SlaveTatsNG_Interface.h>
#include "jcontainers_wrapper.h"
#include "nioverride.h"
#include "UI.h"
#include "spdlog/cfg/helpers.h"
#include "spdlog/sinks/sink.h"
#include "config.h"
#include "glaze/glaze.hpp"

namespace slavetats_ui
{
	const char* const config_file = "data/skse/plugins/SlaveTatsNG/SlaveTatsGUI.json";
}

namespace
{
	std::string get_jcontainers_dllname()
	{
		auto patchVersion = REL::Module::get().version().patch();
		std::string pluginName{ "JContainers64" };
		if (REL::Module::IsVR()) {
			pluginName = "JContainersVR";
		}
		else if (patchVersion == 659 || patchVersion == 1179) {
			pluginName = "JContainersGOG";
		}
		return pluginName;
	}

	void InitializeLoggers(const slavetats_ui::config::ConfigData& cfg)
	{
		spdlog::set_pattern(cfg.logPatternFormat);

		std::string cfg_string = cfg.logLevel;
		for (const auto& [logger_name, level] : cfg.logLevels) {
			cfg_string += std::format(",{}={}", logger_name, level);
		}

		spdlog::cfg::helpers::load_levels(cfg_string);

		auto flush_level = spdlog::level::from_str(cfg.logFlushLevel);
		spdlog::flush_on(flush_level);

		logger::info("Log level of global logger: '{}', flush level of all loggers: '{}'",
			spdlog::level::to_string_view(spdlog::default_logger()->level()),
			spdlog::level::to_string_view(spdlog::default_logger()->flush_level()));
	}

	void messaging_hook(SKSE::MessagingInterface::Message* a_message)
	{
		switch (a_message->type) {
		case SKSE::MessagingInterface::kPostLoad:
		{
			std::string pluginName = get_jcontainers_dllname();
			logger::info("JContainers Plugin Name seems to be: {}", pluginName);
			SKSE::GetMessagingInterface()->RegisterListener(pluginName.c_str(), [](SKSE::MessagingInterface::Message* a_msg) {
				logger::info("a_msg={}, msgtype={}, message_root_interface={}", (void*)a_msg, a_msg ? a_msg->type : -1, (int)jc::message_root_interface);
				if (a_msg && a_msg->type == jc::message_root_interface) {
					const jc::root_interface* root = jc::root_interface::from_void(a_msg->data);
					logger::info("root_interface={}", (void*)root);
					if (root)
						// Seems to be a deadlock or so here, so we defer the actual JContainers initialization
						slavetats_ng::jcwrapper::JCWrapper::get_instance().PreInit(root);
				}
				});
		
			const char* slavetatsPlugin = "SlaveTatsNG";
			SKSE::GetMessagingInterface()->RegisterListener(slavetatsPlugin, [](SKSE::MessagingInterface::Message* a_msg) {
				// logger::info("a_msg={}, msgtype={}, message_root_interface={}", (void*)a_msg, a_msg ? a_msg->type : -1, (int)jc::message_root_interface);
				if (a_msg && a_msg->type == slavetats::interface::MessageType::Interface) {
					const slavetats::Addresses* iface = slavetats::Addresses::from_void(a_msg->data);
					slavetats::interface::address_holder::get()->iface = iface;
					logger::info("SlaveTatsNG Interface found: address = {}", (void*)iface);
					logger::info("simple_add_tattoo: address = {}", (void*)iface->simple_add_tattoo);
				}
				});
		
		
		}
			break;

		case SKSE::MessagingInterface::kPostPostLoad:
			break;

		case SKSE::MessagingInterface::kDataLoaded:
		{
			slavetats_ng::jcwrapper::JCWrapper::get_instance().Init();
			slavetats_ng::nioverride::detail::init();
			slavetats_ng::skee::detail::init();
		}
			break;

		case SKSE::MessagingInterface::kSaveGame:
			break;

		case SKSE::MessagingInterface::kPostLoadGame:
			break;

		default:
			break;
		}
	}
}

bool load_config(const std::string& path, slavetats_ui::config::ConfigData& cfg)
{
	const std::filesystem::path config_path{ path };
	std::error_code             fs_error;

	if (!std::filesystem::exists(config_path, fs_error)) {
		if (fs_error) {
			logger::error("Failed to check config file {}: {}", path, fs_error.message());
			return false;
		}

		// cfg enthält hier die Standardwerte aus ConfigData.
		if (!config_path.parent_path().empty()) {
			std::filesystem::create_directories(config_path.parent_path(), fs_error);
			if (fs_error) {
				logger::error("Failed to create config directory for {}: {}", path, fs_error.message());
				return true;  // Standardwerte trotzdem verwenden
			}
		}

		std::string         buffer;
		constexpr glz::opts write_options{
			.prettify = true
		};

		if (auto ec = glz::write_file_json<write_options>(cfg, path, buffer); ec) {
			logger::error("Failed to write default config {}: {}", path, glz::format_error(ec, buffer));
		}
		else {
			logger::info("Created default config: {}", path);
		}

		return true;
	}

	std::string         buffer;
	constexpr glz::opts read_options{
		.comments = true,
		.error_on_unknown_keys = false
	};

	if (auto ec = glz::read_file_json<read_options>(cfg, path, buffer); ec) {
		logger::error("Failed to parse {}: {}", path, glz::format_error(ec, buffer));
		return false;
	}

	return true;
}

extern "C" __declspec(dllexport) bool SKSEPlugin_Load(const SKSE::LoadInterface* a_skse)
{
	SKSE::Init(a_skse);

	slavetats_ui::config::ConfigData cfg;
	if (load_config(slavetats_ui::config_file, cfg))
		slavetats_ui::config::Config::get_instance().data = cfg;
	else
		logger::error("Parsing failed, using default configuration");

	InitializeLoggers(slavetats_ui::config::Config::get_instance().data);

	logger::info("Game version : {}", a_skse->RuntimeVersion().string());

	const auto messaging = SKSE::GetMessagingInterface();
	messaging->RegisterListener(messaging_hook);

	slavetats_ui::SlaveTatsUI::initialize();
	
	return true;
}
