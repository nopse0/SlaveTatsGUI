#include "win_inspector.h"
#include "model_and_views.h"
//#include "imgui.h"
#include "SKSEMenuFramework.h"
#include <magic_enum.hpp>
#include "slavetats_util.h"
#include "slavetatsng_interface.h"
#include "imgui_utils.h"
#include "combos.h"

namespace slavetats_ui {

	struct win_actor_editor_models {
		actor_model_t*             actor_model;
		area_model_t*              area_model;
		nioverride_model_t*        nioverride_model;
		applied_tattoos_model_t*   actor_tattoos_model;
		slots_model_t*             slots_model;
		selected_slot_model_t*     selected_slot_model;
		selected_section_model_t*  selected_section_model;
		tattoo_in_section_model_t* tattoo_in_section_model;

		win_actor_editor_models();
		~win_actor_editor_models();
	};

	win_actor_editor_models::win_actor_editor_models() {
		actor_model = new actor_model_t();
		area_model = new area_model_t();
		nioverride_model = new nioverride_model_t(actor_model);
		actor_tattoos_model = new applied_tattoos_model_t(actor_model);
		slots_model = new slots_model_t(actor_tattoos_model, nioverride_model);
		selected_slot_model = new selected_slot_model_t(area_model, slots_model);
		selected_section_model = new selected_section_model_t(area_model);
		tattoo_in_section_model = new tattoo_in_section_model_t(area_model, selected_section_model);
	}
	
	win_actor_editor_models::~win_actor_editor_models() {
		delete tattoo_in_section_model;
		delete selected_section_model;
		delete selected_slot_model;
		delete slots_model;
		delete actor_tattoos_model;
		delete nioverride_model;
		delete area_model;
		delete actor_model;
	}

	void combo_section_selector_render(area_model_t* area_model, selected_section_model_t* selected_section_model) {
		ImGuiMCP::PushID("combo_section_selector");
	
		installed_tattoos_model_t* installed_tattoos_model = installed_tattoos_model_t::GetSingleton();

		tattoo_area area = area_model->get_area();
		if (area != tattoo_area::no_value) {
			auto area_tattoos_it = installed_tattoos_model->installed_tattoo_names().find(area);
			if (area_tattoos_it != installed_tattoos_model->installed_tattoo_names().end()) {
				auto& installed_sections = area_tattoos_it->second;

				std::string preview_section("<Select a section>");
				if (selected_section_model->get_selected_section().has_value()) {
					preview_section = selected_section_model->get_selected_section().value().section;
				}
				if (ImGuiMCP::BeginCombo("section", preview_section.c_str(), ImGuiMCP::ImGuiComboFlags_WidthFitPreview | ImGuiMCP::ImGuiComboFlags_HeightLarge))
				{
					for (auto& section : installed_sections)
					{
						bool is_selected = false;
						// I think, I could also simply compare to the preview value here
						if (selected_section_model->get_selected_section().has_value()) {
							auto& selected_section = selected_section_model->get_selected_section().value();
							if (selected_section.area == area && selected_section.section == section.first)
								is_selected = true;
						}

						if (ImGuiMCP::Selectable(section.first.c_str(), is_selected)) {
							selected_section_model->set_selected_section(
								selected_section_model_t::selection{ area, section.first });
						}
					}
					ImGuiMCP::EndCombo();
				}
			}
		}

		ImGuiMCP::PopID();
	}

	void combo_tattoo_in_section_selector_render(area_model_t* area_model, selected_section_model_t* selected_section_model, 
		tattoo_in_section_model_t* tattoo_in_section_model) {
		ImGuiMCP::PushID("combo_tattoo_in_section_selector");
	
		installed_tattoos_model_t* installed_tattoos_model = installed_tattoos_model_t::GetSingleton();

		tattoo_area area = area_model->get_area();
		if (area != tattoo_area::no_value) {
			auto area_tattoos_it = installed_tattoos_model->installed_tattoo_names().find(area);
			if (area_tattoos_it != installed_tattoos_model->installed_tattoo_names().end()) {
				if (selected_section_model->get_selected_section().has_value()) {
					auto& section = selected_section_model->get_selected_section().value();
					auto section_it = area_tattoos_it->second.find(section.section);
					if (section_it != area_tattoos_it->second.end()) {
						auto& installed_tattoos = section_it->second;
						std::string preview_tattoo("<Select a tattoo>");
						if (tattoo_in_section_model->get_selected_tattoo().has_value()) {
							preview_tattoo = tattoo_in_section_model->get_selected_tattoo().value().name;
						}
						if (ImGuiMCP::BeginCombo("tattoo", preview_tattoo.c_str(), ImGuiMCP::ImGuiComboFlags_WidthFitPreview | ImGuiMCP::ImGuiComboFlags_HeightLarge))
						{
							for (auto& tattoo : installed_tattoos) {
								bool is_selected = false;
								if (tattoo_in_section_model->get_selected_tattoo().has_value()) {
									auto& selected_tattoo = tattoo_in_section_model->get_selected_tattoo().value();
									if (selected_tattoo.area == area && selected_tattoo.section == section.section && selected_tattoo.name == tattoo.first
										&& selected_tattoo.tattoo_id == tattoo.second)
										is_selected = true;
								}
								if (ImGuiMCP::Selectable(tattoo.first.c_str(), is_selected)) {
									tattoo_in_section_model->set_selected_tattoo(
										tattoo_in_section_model_t::selection{ area, section.section, tattoo.first, tattoo.second });
								}
							}
							ImGuiMCP::EndCombo();
						}
					}
				}
			}
		}
		ImGuiMCP::PopID();
	}

	void  buttons_apply_tattoos(selected_slot_model_t* selected_slot, tattoo_in_section_model_t* tattoo_in_section) {
		if (selected_slot->selected_slot().has_value()) {
			if (selected_slot->selected_slot().value().tattoo_id == 0) {
				if (tattoo_in_section->get_selected_tattoo().has_value()) {
					if (ImGuiMCP::Button("Apply new tattoo")) {
						logger::info("'Apply new tattoo' was pressed");
						ImGuiMCP::OpenPopup("Apply new tattoo");
					}
				}
			}
			else {
				if (ImGuiMCP::Button("Remove tattoo")) {
					logger::info("'Remove tattoo' was pressed");
					ImGuiMCP::OpenPopup("Remove tattoo");
				}
				if (tattoo_in_section->get_selected_tattoo().has_value()) {
					ImGuiMCP::SameLine();
					if (selected_slot->selected_slot().value().name == tattoo_in_section->get_selected_tattoo().value().name) {
						if (ImGuiMCP::Button("Re-apply tattoo (reset attributes)")) {
							logger::info("'Re-apply tattoo' was pressed");
							ImGuiMCP::OpenPopup("Re-apply tattoo");
						}
					}
					else {
						if (ImGuiMCP::Button("Replace tattoo")) {
							logger::info("'Replace tattoo' was pressed");
							ImGuiMCP::OpenPopup("Replace tattoo");
						}
					}
				}
			}
		}
	}

	void popup_apply_new_tattoo(actor_model_t* actor_model, selected_slot_model_t* selected_slot, tattoo_in_section_model_t* tattoo_in_section,
		applied_tattoos_model_t* applied_tattoos, nioverride_model_t* nioverride_model, ImGuiMCP::ImGuiID idSuccess, ImGuiMCP::ImGuiID idError) {

		auto actor = actor_model->get_actor();
		if (actor) {
			if (selected_slot->selected_slot().has_value() && tattoo_in_section->get_selected_tattoo().has_value()) {
				if (ImGuiMCP::BeginPopupModal("Apply new tattoo", NULL, ImGuiMCP::ImGuiWindowFlags_AlwaysAutoResize))
				{
					auto& slot_info = selected_slot->selected_slot().value();
					auto& tattoo = tattoo_in_section->get_selected_tattoo().value();
					std::string text(std::format(
						"Apply new tattoo in {}[{}] ?\n"
						"new tattoo will be: section = '{}', name = '{}'",
						magic_enum::enum_name(slot_info.area), slot_info.slot_num,
						tattoo.section, tattoo.name
					));
					ImGuiMCP::Text(text.c_str());

					if (ImGuiMCP::Button("OK", ImGuiMCP::ImVec2(120, 0))) {
						int new_tattoo = slavetats::add_and_get_tattoo(actor, tattoo.tattoo_id, slot_info.slot_num);
						ImGuiMCP::CloseCurrentPopup();
						if (new_tattoo) {
							ImGuiMCP::OpenPopup(idSuccess);
						}
						else
							ImGuiMCP::OpenPopup(idError);
					}

					ImGuiMCP::SameLine();
					ImGuiMCP::SetItemDefaultFocus();
					if (ImGuiMCP::Button("Cancel", ImGuiMCP::ImVec2(120, 0))) {
						ImGuiMCP::CloseCurrentPopup();
					}
					ImGuiMCP::EndPopup();
				}
			}
		}
	}

	void popup_remove_tattoo(actor_model_t* actor_model, selected_slot_model_t* selected_slot, applied_tattoos_model_t* applied_tattoos, 
		nioverride_model_t* nioverride_model, ImGuiMCP::ImGuiID idSuccess, ImGuiMCP::ImGuiID idError) {
		auto actor = actor_model->get_actor();
		if (actor) {
			if (selected_slot->selected_slot().has_value()) {
				auto& slot_info = selected_slot->selected_slot().value();

				if (ImGuiMCP::BeginPopupModal("Remove tattoo", NULL, ImGuiMCP::ImGuiWindowFlags_AlwaysAutoResize))
				{
					std::string text(std::format(
						"Remove tattoo in {}[{}] ?\n"
						"Currently applied tattoo is: section = '{}', name = '{}' ?",
						magic_enum::enum_name(slot_info.area), slot_info.slot_num, slot_info.section, slot_info.name));
					ImGuiMCP::Text(text.c_str());

					if (ImGuiMCP::Button("OK", ImGuiMCP::ImVec2(120, 0))) {
						bool error = slavetats::remove_tattoo_from_slot(actor, magic_enum::enum_name(slot_info.area), slot_info.slot_num);
						ImGuiMCP::CloseCurrentPopup();
						if (!error) {
							ImGuiMCP::OpenPopup(idSuccess);
						} 
						else
							ImGuiMCP::OpenPopup(idError);
					}

					ImGuiMCP::SameLine();
					ImGuiMCP::SetItemDefaultFocus();
					if (ImGuiMCP::Button("Cancel", ImGuiMCP::ImVec2(120, 0))) {
						ImGuiMCP::CloseCurrentPopup();
					}

					ImGuiMCP::EndPopup();
				}
			}
		}
	}

	void popup_reapply_tattoo(actor_model_t* actor_model, selected_slot_model_t* selected_slot, tattoo_in_section_model_t* tattoo_in_section,
		applied_tattoos_model_t* applied_tattoos, nioverride_model_t* nioverride_model, ImGuiMCP::ImGuiID idSuccess, ImGuiMCP::ImGuiID idError) {

		auto actor = actor_model->get_actor();
		if (actor) {
			if (selected_slot->selected_slot().has_value() && tattoo_in_section->get_selected_tattoo().has_value()) {
				auto& slot_info = selected_slot->selected_slot().value();
				auto& tattoo = tattoo_in_section->get_selected_tattoo().value();

				if (ImGuiMCP::BeginPopupModal("Re-apply tattoo", NULL, ImGuiMCP::ImGuiWindowFlags_AlwaysAutoResize))
				{
					std::string text(std::format(
						"Re-apply tattoo in {}[{}] ?\n"
						"Tattoo is: section = '{}', name = '{}' ? \n"
						"This will reset the tattoo attributes to their defaults.",
						magic_enum::enum_name(slot_info.area), slot_info.slot_num, slot_info.section, slot_info.name));
					ImGuiMCP::Text(text.c_str());

					if (ImGuiMCP::Button("OK", ImGuiMCP::ImVec2(120, 0))) {
						int new_tattoo = slavetats::add_and_get_tattoo(actor, tattoo.tattoo_id, slot_info.slot_num);
						ImGuiMCP::CloseCurrentPopup();
						if (new_tattoo) {
							ImGuiMCP::OpenPopup(idSuccess);
						}
						else
							ImGuiMCP::OpenPopup(idError);
					}

					ImGuiMCP::SameLine();
					ImGuiMCP::SetItemDefaultFocus();
					if (ImGuiMCP::Button("Cancel", ImGuiMCP::ImVec2(120, 0))) {
						ImGuiMCP::CloseCurrentPopup();
					}

					ImGuiMCP::EndPopup();
				}
			}
		}
	}

	void popup_replace_tattoo(actor_model_t* actor_model, selected_slot_model_t* selected_slot, tattoo_in_section_model_t* tattoo_in_section,
		applied_tattoos_model_t* applied_tattoos, nioverride_model_t* nioverride_model, ImGuiMCP::ImGuiID idSuccess, ImGuiMCP::ImGuiID idError) {

		auto actor = actor_model->get_actor();
		if (actor) {
			if (selected_slot->selected_slot().has_value() && tattoo_in_section->get_selected_tattoo().has_value()) {
				auto& slot_info = selected_slot->selected_slot().value();
				auto& tattoo = tattoo_in_section->get_selected_tattoo().value();

				if (ImGuiMCP::BeginPopupModal("Replace tattoo", NULL, ImGuiMCP::ImGuiWindowFlags_AlwaysAutoResize))
				{
					std::string text(std::format(
						"Replace tattoo in {}[{}] ?\n"
						"current tattoo is: section = '{}', name = '{}'\n"
						"new tattoo will be: section = '{}', name = '{}'",
						magic_enum::enum_name(slot_info.area), slot_info.slot_num,
						slot_info.section, slot_info.name,
						tattoo.section, tattoo.name
					));
					ImGuiMCP::Text(text.c_str());

					if (ImGuiMCP::Button("OK", ImGuiMCP::ImVec2(120, 0))) {
						int new_tattoo = 0;
						if (!slavetats::tattoo_matches(tattoo.tattoo_id, slot_info.tattoo_id)) {
							new_tattoo = slavetats::add_and_get_tattoo(actor, tattoo.tattoo_id, slot_info.slot_num);
						}
						ImGuiMCP::CloseCurrentPopup();
						if (new_tattoo) {
							ImGuiMCP::OpenPopup(idSuccess);
						}
						else
							ImGuiMCP::OpenPopup(idError);
					}
					
					ImGuiMCP::SameLine();
					ImGuiMCP::SetItemDefaultFocus();
					if (ImGuiMCP::Button("Cancel", ImGuiMCP::ImVec2(120, 0))) {
						ImGuiMCP::CloseCurrentPopup();
					}

					ImGuiMCP::EndPopup();
				}
			}
		}
	}

	void widget_actor_editor_render() {

		static win_actor_editor_models* models = new win_actor_editor_models();

		ImGuiMCP::ImGuiID successPopupId;
		ImGuiMCP::ImGuiID errorPopupId;
		bool onSuccess = false;
		begin_confirmation_popups(&successPopupId, &errorPopupId, &onSuccess);
		if (onSuccess) {
			refresh_models(models->actor_model, models->actor_tattoos_model, models->nioverride_model);
		}

		ImGuiMCP::PushID("win_actor_editor");

		slavetats_model_t::GetSingleton()->refresh();

		combo_actor_selector_render(models->actor_model);

		// Show tattoo version of the selected actor
		if (!models->actor_tattoos_model->tattoo_version().empty()) {
			ImGuiMCP::SameLine();
			ImGuiMCP::Text("(v%s)", models->actor_tattoos_model->tattoo_version().c_str());
		}

		ImGuiMCP::SameLine();
		combo_area_selector_render(models->area_model);

		combo_slot_selector_render(true, models->slots_model, models->area_model, models->selected_slot_model);

		combo_section_selector_render(models->area_model, models->selected_section_model);

		combo_tattoo_in_section_selector_render(models->area_model, models->selected_section_model, models->tattoo_in_section_model);

		buttons_apply_tattoos(models->selected_slot_model, models->tattoo_in_section_model);

		// define popups, which can be shown via the buttons above
		bool confirmed = false;
		popup_apply_new_tattoo(models->actor_model, models->selected_slot_model, models->tattoo_in_section_model,
			models->actor_tattoos_model, models->nioverride_model, successPopupId, errorPopupId);
		popup_remove_tattoo(models->actor_model, models->selected_slot_model, models->actor_tattoos_model, models->nioverride_model,
			successPopupId, errorPopupId);
		popup_reapply_tattoo(models->actor_model, models->selected_slot_model, models->tattoo_in_section_model,
			models->actor_tattoos_model, models->nioverride_model, successPopupId, errorPopupId);
		popup_replace_tattoo(models->actor_model, models->selected_slot_model, models->tattoo_in_section_model,
			models->actor_tattoos_model, models->nioverride_model, successPopupId, errorPopupId);

		ImGuiMCP::PopID();

	}


}

