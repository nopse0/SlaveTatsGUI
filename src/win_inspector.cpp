#include "win_inspector.h"

//#include "imgui.h"
#include "SKSEMenuFramework.h"
#include "model_and_views.h"
#include "combos.h"

namespace slavetats_ui {

	struct win_inspector_models {
		actor_model_t* actor_model;
		area_model_t* area_model;
		nioverride_model_t* nioverride_model;
		applied_tattoos_model_t* actor_tattoos_model;

		win_inspector_models();
		~win_inspector_models();
	};

	win_inspector_models::win_inspector_models() {
		actor_model = new actor_model_t();
		area_model = new area_model_t();
		nioverride_model = new nioverride_model_t(actor_model);
		actor_tattoos_model = new applied_tattoos_model_t(actor_model);
	}

	win_inspector_models::~win_inspector_models() {
		delete actor_tattoos_model;
		delete nioverride_model;
		delete area_model;
		delete actor_model;
	}

	void tree_overlay_infos_render(area_model_t* area_model, applied_tattoos_model_t* applied_tattoos, nioverride_model_t* nioverride_model) {

		if (area_model->get_area() != tattoo_area::no_value, applied_tattoos->tattoos().has_value() && applied_tattoos->tattoo_ids().has_value()
			&& nioverride_model->overrides().has_value()) {

			auto& tattoos = applied_tattoos->tattoos().value();
			auto& tattoo_ids = applied_tattoos->tattoo_ids().value();
			auto& overrides = nioverride_model->overrides().value();
			auto area = area_model->get_area();
			ImGuiMCP::ImGuiTreeNodeFlags slot_tree_flags = ImGuiMCP::ImGuiTreeNodeFlags_Framed; // | ImGuiTreeNodeFlags_DefaultOpen;

			auto num_slots = get_num_slots(area);
			if (ImGuiMCP::TreeNodeEx("Slots", slot_tree_flags | ImGuiMCP::ImGuiTreeNodeFlags_DefaultOpen)) {
				for (int slot = 0; slot < num_slots; slot++) {
					// NiOverride display
					auto override_it = overrides.find(tattoo_key{ area, slot });
					// SlaveTats display
					std::optional<const jfields_t*> tattoo_fields_opt;
					auto tattoo_id_it = tattoo_ids.find(tattoo_key{ area, slot });
					if (tattoo_id_it != tattoo_ids.end()) {
						auto tattoo_it = tattoos.find(tattoo_id_it->second);
						if (tattoo_it != tattoos.end()) {
							tattoo_fields_opt = &(tattoo_it->second);
						}
					}

					if (override_it != overrides.end() || tattoo_fields_opt.has_value()) {

						auto title = std::format("{} {}", magic_enum::enum_name(area), slot);
						if (ImGuiMCP::TreeNodeEx(title.c_str(), slot_tree_flags))
						{
							// NiOverride part
							if (override_it != overrides.end()) {
								if (ImGuiMCP::TreeNodeEx("NiOverride", slot_tree_flags)) {

									ImGuiMCP::ImGuiTableFlags table_flags = ImGuiMCP::ImGuiTableFlags_Resizable | ImGuiMCP::ImGuiTableFlags_Hideable |
										ImGuiMCP::ImGuiTableFlags_RowBg | ImGuiMCP::ImGuiTableFlags_BordersOuter | ImGuiMCP::ImGuiTableFlags_BordersV;

									if (ImGuiMCP::BeginTable("overrides", 5, table_flags)) {
										ImGuiMCP::TableSetupColumn("key", ImGuiMCP::ImGuiTableColumnFlags_WidthFixed);
										ImGuiMCP::TableSetupColumn("index", ImGuiMCP::ImGuiTableColumnFlags_WidthFixed);
										ImGuiMCP::TableSetupColumn("name", ImGuiMCP::ImGuiTableColumnFlags_WidthFixed);
										ImGuiMCP::TableSetupColumn("type", ImGuiMCP::ImGuiTableColumnFlags_WidthFixed);
										ImGuiMCP::TableSetupColumn("value");
										ImGuiMCP::TableHeadersRow();

										for (auto& ovl : override_it->second) {
											ImGuiMCP::TableNextRow();

											ImGuiMCP::TableSetColumnIndex(0);
											ImGuiMCP::TextUnformatted(std::format("{}", ovl.first.key).c_str());

											ImGuiMCP::TableSetColumnIndex(1);
											ImGuiMCP::TextUnformatted(std::format("{}", ovl.first.index).c_str());

											auto ovl_def = ni_override_definitions.find(ovl.first);
											if (ovl_def != ni_override_definitions.end()) {
												ImGuiMCP::TableSetColumnIndex(2);
												ImGuiMCP::TextUnformatted(ovl_def->second.name);
												switch (ovl_def->second.type) {
												case ni_override_type::ni_int:
													ImGuiMCP::TableSetColumnIndex(3);
													ImGuiMCP::TextUnformatted("ni_int");
													ImGuiMCP::TableSetColumnIndex(4);
													ImGuiMCP::TextUnformatted(std::format("{}", std::get<int>(ovl.second)).c_str());
													break;
												case ni_override_type::ni_float:
													ImGuiMCP::TableSetColumnIndex(3);
													ImGuiMCP::TextUnformatted("ni_float");
													ImGuiMCP::TableSetColumnIndex(4);
													ImGuiMCP::TextUnformatted(std::format("{}", std::get<float>(ovl.second)).c_str());
													break;
												case ni_override_type::ni_string:
													ImGuiMCP::TableSetColumnIndex(3);
													ImGuiMCP::TextUnformatted("ni_string");
													ImGuiMCP::TableSetColumnIndex(4);
													ImGuiMCP::TextUnformatted(std::get<std::string>(ovl.second).c_str());
													break;
												case ni_override_type::ni_texture_set:
													ImGuiMCP::TableSetColumnIndex(3);
													ImGuiMCP::TextUnformatted("ni_texture_set");
													ImGuiMCP::TableSetColumnIndex(4);
													ImGuiMCP::TextUnformatted("??? texture set ???");
													break;
												}
											}
										}
										ImGuiMCP::EndTable();
									}
									ImGuiMCP::TreePop();
								}
							} // NiOverride part end

							// SlaveTats part
							if (tattoo_fields_opt.has_value()) {
								if (ImGuiMCP::TreeNodeEx("SlaveTats", slot_tree_flags)) {
									ImGuiMCP::ImGuiTableFlags table_flags = ImGuiMCP::ImGuiTableFlags_Resizable | ImGuiMCP::ImGuiTableFlags_Hideable |
										ImGuiMCP::ImGuiTableFlags_RowBg | ImGuiMCP::ImGuiTableFlags_BordersOuter | ImGuiMCP::ImGuiTableFlags_BordersV;
									if (ImGuiMCP::BeginTable("overrides", 3, table_flags)) {
										ImGuiMCP::TableSetupColumn("key", ImGuiMCP::ImGuiTableColumnFlags_WidthFixed);
										ImGuiMCP::TableSetupColumn("type", ImGuiMCP::ImGuiTableColumnFlags_WidthFixed);
										ImGuiMCP::TableSetupColumn("value");
										ImGuiMCP::TableHeadersRow();
										for (auto& field : *tattoo_fields_opt.value()) {
											ImGuiMCP::TableNextRow();
											ImGuiMCP::TableSetColumnIndex(0);
											ImGuiMCP::TextUnformatted(field.first.c_str());
											auto& jvalue = field.second;
											if (jvalue.type == jvalue_type::j_int) {
												ImGuiMCP::TableSetColumnIndex(1);
												ImGuiMCP::TextUnformatted("Int");
												ImGuiMCP::TableSetColumnIndex(2);
												ImGuiMCP::TextUnformatted(std::format("{}", std::get<int>(jvalue.value)).c_str());
											}
											else if (jvalue.type == jvalue_type::j_float) {
												ImGuiMCP::TableSetColumnIndex(1);
												ImGuiMCP::TextUnformatted("Float");
												ImGuiMCP::TableSetColumnIndex(2);
												ImGuiMCP::TextUnformatted(std::format("{}", std::get<float>(jvalue.value)).c_str());
											}
											else if (jvalue.type == jvalue_type::j_string) {
												ImGuiMCP::TableSetColumnIndex(1);
												ImGuiMCP::TextUnformatted("String");
												ImGuiMCP::TableSetColumnIndex(2);
												ImGuiMCP::TextUnformatted(std::get<std::string>(jvalue.value).c_str());
											}
											else {
												ImGuiMCP::TableSetColumnIndex(1);
												ImGuiMCP::TextUnformatted(magic_enum::enum_name(jvalue.type).data());
												ImGuiMCP::TableSetColumnIndex(2);
												ImGuiMCP::TextUnformatted("???");
											}
										}
										ImGuiMCP::EndTable();
									}
									ImGuiMCP::TreePop();
								}

							}

							ImGuiMCP::TreePop();
						}
					}
				}

				ImGuiMCP::TreePop();
			}
		}
	}

	void widget_inspector_render() {

		//if (!ImGuiMCP::Begin("[SlaveTats] Inspector", window_shown)) {
		//	ImGuiMCP::End();
		//	return;
		//}

		//std::thread t1
		//{
		//	[&] {

		static win_inspector_models* models = new win_inspector_models();

		ImGuiMCP::PushID("win_inspector");

		slavetats_model_t::GetSingleton()->refresh();

		combo_actor_selector_render(models->actor_model);

		// Show tattoo version of the selected actor
		if (!models->actor_tattoos_model->tattoo_version().empty()) {
			ImGuiMCP::SameLine();
			ImGuiMCP::Text("(v%s)", models->actor_tattoos_model->tattoo_version().c_str());
		}

		ImGuiMCP::SameLine();
		combo_area_selector_render(models->area_model);

		tree_overlay_infos_render(models->area_model, models->actor_tattoos_model, models->nioverride_model);

		ImGuiMCP::PopID();

		// ImGuiMCP::End();


		//            }
		//        };
		//        t1.join();

	}

}
