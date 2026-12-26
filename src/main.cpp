#include <SlaveTatsNG_Interface.h>
#include "jcontainers_wrapper.h"
#include "nioverride.h"
#include "UI.h"
#include "spdlog/cfg/helpers.h"
#include "spdlog/sinks/sink.h"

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

	void InitializeLoggers()
	{
		spdlog::level::level_enum global_level = spdlog::level::info;
		std::string               cfg_string = "";

		logger::info("InitializeLogging no ini, using defaults");
		cfg_string = "info";  // Fallback

		// Fallback-Pattern für den Fehlerfall
		if (auto def_logger = spdlog::default_logger()) {
			for (auto& sink : def_logger->sinks()) {
				sink->set_pattern("[%T.%f] [%n] [%L] %v");
			}
		}

		// 3. Magierunde: spdlog konfigurieren!
		// Übergibt z.B.: "info,event_chain=debug,network=err"
		logger::info("InitializeLoggers cfg_string = {}", cfg_string);
		spdlog::cfg::helpers::load_levels(cfg_string);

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

extern "C" __declspec(dllexport) bool SKSEPlugin_Load(const SKSE::LoadInterface* a_skse)
{
	SKSE::Init(a_skse);

	InitializeLoggers();

	logger::info("Game version : {}", a_skse->RuntimeVersion().string());

	const auto messaging = SKSE::GetMessagingInterface();
	messaging->RegisterListener(messaging_hook);

	slavetats_ui::SlaveTatsUI::initialize();
	
	return true;
}
