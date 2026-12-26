#include "win_shader.h"

#include "SKSEMenuFramework.h"
#include "model_and_views.h"
#include "combos.h"
#include "nioverride.h"

namespace slavetats_ui {

	struct win_shader_models {
		actor_model_t* actor_model;
		area_model_t* area_model;
		shader_model_t* shader_model;

		win_shader_models();
		~win_shader_models();
	};

	win_shader_models::win_shader_models() {
		actor_model = new actor_model_t();
		area_model = new area_model_t();
		shader_model = new shader_model_t(actor_model, false);
	}

	win_shader_models::~win_shader_models() {
		delete shader_model;
		delete area_model;
		delete actor_model;
	}

	void tree_shader_props_render(area_model_t* area_model, shader_model_t* shader_model, bool first_person) {

		if (area_model->get_area() != tattoo_area::no_value, shader_model->shader_props().has_value()) {

			auto& props = shader_model->shader_props().value();
			auto area = area_model->get_area();
			ImGuiMCP::ImGuiTreeNodeFlags slot_tree_flags = ImGuiMCP::ImGuiTreeNodeFlags_Framed; // | ImGuiTreeNodeFlags_DefaultOpen;

			auto num_slots = get_num_slots(area);
			if (ImGuiMCP::TreeNodeEx("Slots", slot_tree_flags | ImGuiMCP::ImGuiTreeNodeFlags_DefaultOpen)) {
				for (int slot = 0; slot < num_slots; slot++) {
					// Shader props display
					auto props_it = props.find(tattoo_key{ area, slot });
					if (props_it != props.end()) {
						auto title = std::format("{} {}", magic_enum::enum_name(area), slot);
						if (ImGuiMCP::TreeNodeEx(title.c_str(), slot_tree_flags))
						{
							// Material properties
							if (ImGuiMCP::TreeNodeEx("Material Properties", slot_tree_flags)) {

								ImGuiMCP::ImGuiTableFlags table_flags = ImGuiMCP::ImGuiTableFlags_Resizable | ImGuiMCP::ImGuiTableFlags_Hideable |
									ImGuiMCP::ImGuiTableFlags_RowBg | ImGuiMCP::ImGuiTableFlags_BordersOuter | ImGuiMCP::ImGuiTableFlags_BordersV;

								if (ImGuiMCP::BeginTable("overrides", 5, table_flags)) {
									ImGuiMCP::TableSetupColumn("key", ImGuiMCP::ImGuiTableColumnFlags_WidthFixed);
									ImGuiMCP::TableSetupColumn("index", ImGuiMCP::ImGuiTableColumnFlags_WidthFixed);
									ImGuiMCP::TableSetupColumn("name", ImGuiMCP::ImGuiTableColumnFlags_WidthFixed);
									ImGuiMCP::TableSetupColumn("type", ImGuiMCP::ImGuiTableColumnFlags_WidthFixed);
									ImGuiMCP::TableSetupColumn("value");
									ImGuiMCP::TableHeadersRow();

									for (auto& ovl : props_it->second.overrides) {
										ImGuiMCP::TableNextRow();

										ImGuiMCP::TableSetColumnIndex(0);
										ImGuiMCP::TextUnformatted(std::format("{}", ovl.first.key).c_str());

										ImGuiMCP::TableSetColumnIndex(1);
										ImGuiMCP::TextUnformatted(std::format("{}", ovl.first.index).c_str());

										auto ovl_def = ni_override_definitions.find(ovl.first);
										if (ovl_def != ni_override_definitions.end()) {
											ImGuiMCP::TableSetColumnIndex(2);
											ImGuiMCP::TextUnformatted(ovl_def->second.name);

											ImGuiMCP::TableSetColumnIndex(3);
											ImGuiMCP::TextUnformatted(magic_enum::enum_name(ovl_def->second.type).data());

											ImGuiMCP::TableSetColumnIndex(4);
											std::visit([&ovl](const auto& val) {
												using T = std::decay_t<decltype(val)>;
												if constexpr (std::is_same_v<T, std::monostate>) {
													ImGuiMCP::TextDisabled("Null");
												}
												else if constexpr (std::is_same_v<T, int>) {
													if (ovl.first.key == 0 || ovl.first.key == 7) {
														ImGuiMCP::TextUnformatted(std::format("0x{:08X} ({})", static_cast<uint32_t>(val), val).c_str());
													}
													else {
														ImGuiMCP::TextUnformatted(std::format("{}", val).c_str());
													}
												}
												else if constexpr (std::is_same_v<T, float>) {
													ImGuiMCP::TextUnformatted(std::format("{:.4f}", val).c_str());
												}
												else if constexpr (std::is_same_v<T, std::string>) {
													ImGuiMCP::TextUnformatted(val.c_str());
												}
												}, ovl.second);
										}

									}
									ImGuiMCP::EndTable();
								}
								ImGuiMCP::TreePop();
							}
							
							// Alpha properties
							if (ImGuiMCP::TreeNodeEx("Alpha Properties", slot_tree_flags)) {

								ImGuiMCP::ImGuiTableFlags table_flags = ImGuiMCP::ImGuiTableFlags_Resizable | ImGuiMCP::ImGuiTableFlags_Hideable |
									ImGuiMCP::ImGuiTableFlags_RowBg | ImGuiMCP::ImGuiTableFlags_BordersOuter | ImGuiMCP::ImGuiTableFlags_BordersV;

								if (ImGuiMCP::BeginTable("alphaprops", 2, table_flags)) {
									ImGuiMCP::TableSetupColumn("name", ImGuiMCP::ImGuiTableColumnFlags_WidthFixed);
									ImGuiMCP::TableSetupColumn("value");
									ImGuiMCP::TableHeadersRow();

									if (props_it->second.alpha.has_value()) {
										const auto& alpha = props_it->second.alpha.value();

										ImGuiMCP::TableNextRow();
										ImGuiMCP::TableSetColumnIndex(0);
										ImGuiMCP::TextUnformatted("blendEnabled");
										ImGuiMCP::TableSetColumnIndex(1);
										ImGuiMCP::TextUnformatted(alpha.blendEnabled?"true" : "false");

										ImGuiMCP::TableNextRow();
										ImGuiMCP::TableSetColumnIndex(0);
										ImGuiMCP::TextUnformatted("testEnabled");
										ImGuiMCP::TableSetColumnIndex(1);
										ImGuiMCP::TextUnformatted(alpha.testEnabled ? "true" : "false");

										ImGuiMCP::TableNextRow();
										ImGuiMCP::TableSetColumnIndex(0);
										ImGuiMCP::TextUnformatted("threshold");
										ImGuiMCP::TableSetColumnIndex(1);
										ImGuiMCP::TextUnformatted(std::format("{}", alpha.threshold).c_str());

										ImGuiMCP::TableNextRow();
										ImGuiMCP::TableSetColumnIndex(0);
										ImGuiMCP::TextUnformatted("alphaFlags");
										ImGuiMCP::TableSetColumnIndex(1);
										ImGuiMCP::TextUnformatted(std::format("{:04X}", alpha.alphaFlags).c_str());

										ImGuiMCP::TableNextRow();
										ImGuiMCP::TableSetColumnIndex(0);
										ImGuiMCP::TextUnformatted("srcBlend");
										ImGuiMCP::TableSetColumnIndex(1);
										ImGuiMCP::TextUnformatted(magic_enum::enum_name(alpha.srcBlend).data());

										ImGuiMCP::TableNextRow();
										ImGuiMCP::TableSetColumnIndex(0);
										ImGuiMCP::TextUnformatted("dstBlend");
										ImGuiMCP::TableSetColumnIndex(1);
										ImGuiMCP::TextUnformatted(magic_enum::enum_name(alpha.dstBlend).data());
									}


									ImGuiMCP::EndTable();
								}
								ImGuiMCP::TreePop();
							}

							// Alpha properties
							if (ImGuiMCP::TreeNodeEx("Shader Flags", slot_tree_flags)) {

								ImGuiMCP::ImGuiTableFlags table_flags = ImGuiMCP::ImGuiTableFlags_Resizable | ImGuiMCP::ImGuiTableFlags_Hideable |
									ImGuiMCP::ImGuiTableFlags_RowBg | ImGuiMCP::ImGuiTableFlags_BordersOuter | ImGuiMCP::ImGuiTableFlags_BordersV;

								if (ImGuiMCP::BeginTable("alphaprops", 2, table_flags)) {
									ImGuiMCP::TableSetupColumn("name", ImGuiMCP::ImGuiTableColumnFlags_WidthFixed);
									ImGuiMCP::TableSetupColumn("value");
									ImGuiMCP::TableHeadersRow();

									if (props_it->second.flags.has_value()) {
										const auto& flags = props_it->second.flags.value();

										ImGuiMCP::TableNextRow();
										ImGuiMCP::TableSetColumnIndex(0);
										ImGuiMCP::TextUnformatted("isDecal");
										ImGuiMCP::TableSetColumnIndex(1);
										ImGuiMCP::TextUnformatted(flags.isDecal ? "true" : "false");

										ImGuiMCP::TableNextRow();
										ImGuiMCP::TableSetColumnIndex(0);
										ImGuiMCP::TextUnformatted("isDynamicDecal");
										ImGuiMCP::TableSetColumnIndex(1);
										ImGuiMCP::TextUnformatted(flags.isDynamicDecal ? "true" : "false");

										ImGuiMCP::TableNextRow();
										ImGuiMCP::TableSetColumnIndex(0);
										ImGuiMCP::TextUnformatted("hasZWrite");
										ImGuiMCP::TableSetColumnIndex(1);
										ImGuiMCP::TextUnformatted(flags.hasZWrite ? "true" : "false");

										ImGuiMCP::TableNextRow();
										ImGuiMCP::TableSetColumnIndex(0);
										ImGuiMCP::TextUnformatted("hasZTest");
										ImGuiMCP::TableSetColumnIndex(1);
										ImGuiMCP::TextUnformatted(flags.hasZTest ? "true" : "false");

										ImGuiMCP::TableNextRow();
										ImGuiMCP::TableSetColumnIndex(0);
										ImGuiMCP::TextUnformatted("hasEmit");
										ImGuiMCP::TableSetColumnIndex(1);
										ImGuiMCP::TextUnformatted(flags.hasEmit ? "true" : "false");

										ImGuiMCP::TableNextRow();
										ImGuiMCP::TableSetColumnIndex(0);
										ImGuiMCP::TextUnformatted("isSkinned");
										ImGuiMCP::TableSetColumnIndex(1);
										ImGuiMCP::TextUnformatted(flags.isSkinned ? "true" : "false");

										ImGuiMCP::TableNextRow();
										ImGuiMCP::TableSetColumnIndex(0);
										ImGuiMCP::TextUnformatted("rawFlags");
										ImGuiMCP::TableSetColumnIndex(1);
										ImGuiMCP::TextUnformatted(std::format("{:016X}", flags.rawFlags).c_str());
									}
									ImGuiMCP::EndTable();
								}

								ImGuiMCP::TreePop();
							}
						
							ImGuiMCP::TreePop();
						}
					}
				}
				ImGuiMCP::TreePop();
			}
		}
	}

	void widget_shader_1st_render() {
		namespace skee = slavetats_ng::skee;

		static win_shader_models* models = new win_shader_models();

		ImGuiMCP::PushID("win_shader_1st");

		combo_actor_selector_render(models->actor_model);
		ImGuiMCP::SameLine();
		combo_area_selector_render(models->area_model);

		tree_shader_props_render(models->area_model, models->shader_model, true);

		ImGuiMCP::PopID();
	}

	void widget_shader_3rd_render() {
		namespace skee = slavetats_ng::skee;

		static win_shader_models* models = new win_shader_models();

		ImGuiMCP::PushID("win_shader_3rd");

		combo_actor_selector_render(models->actor_model);
		ImGuiMCP::SameLine();
		combo_area_selector_render(models->area_model);

		tree_shader_props_render(models->area_model, models->shader_model, false);

		ImGuiMCP::PopID();
	}


}
