#include "win_field_editor.h"
//#include "imgui.h"
#include "SKSEMenuFramework.h"
#include "model_and_views.h"
#include "combos.h"
#include "tattoo_field_db.h"
#include "editors.h"
#include "magic_enum/magic_enum_all.hpp"
#include "imgui_utils.h"

namespace slavetats_ui {

	struct win_field_editor_models {
		actor_model_t* actor_model;
		area_model_t* area_model;
		nioverride_model_t* nioverride_model;
		applied_tattoos_model_t* actor_tattoos_model;
		slots_model_t* slots_model;
		selected_slot_model_t* selected_slot_model;
		field_in_tattoo_model_t* field_in_tattoo_model;
		field_editor_int_model_t* field_editor_int_model;
		field_editor_float_model_t* field_editor_float_model;
		field_editor_string_model_t* field_editor_string_model;

		win_field_editor_models();
		~win_field_editor_models();
	};

	win_field_editor_models::win_field_editor_models() {
		actor_model = new actor_model_t();
		area_model = new area_model_t();
		nioverride_model = new nioverride_model_t(actor_model);
		actor_tattoos_model = new applied_tattoos_model_t(actor_model);
		slots_model = new slots_model_t(actor_tattoos_model, nioverride_model);
		selected_slot_model = new selected_slot_model_t(area_model, slots_model);
		field_in_tattoo_model = new field_in_tattoo_model_t(actor_tattoos_model, selected_slot_model);
		field_editor_int_model = new field_editor_int_model_t(field_in_tattoo_model);
		field_editor_float_model = new field_editor_float_model_t(field_in_tattoo_model);
		field_editor_string_model = new field_editor_string_model_t(field_in_tattoo_model);
	}

	win_field_editor_models::~win_field_editor_models() {
		delete field_editor_string_model;
		delete field_editor_float_model;
		delete field_editor_int_model;
		delete field_in_tattoo_model;
		delete selected_slot_model;
		delete slots_model;
		delete actor_tattoos_model;
		delete nioverride_model;
		delete area_model;
		delete actor_model;
	}

	void table_field_selector_render(ImGuiMCP::ImGuiTableFlags table_flags, applied_tattoos_model_t* applied_tattoos_model, selected_slot_model_t* selected_slot_model,
		field_in_tattoo_model_t* selected_field_model) {
		ImGuiMCP::PushID("table_field_selector");
		
		if (selected_slot_model->selected_slot().has_value() && applied_tattoos_model->tattoos().has_value()) {
			auto& tattoos = applied_tattoos_model->tattoos().value();
			auto& selected_slot = selected_slot_model->selected_slot().value();
			if (selected_slot.tattoo_id) {
				auto tattoo_id = selected_slot.tattoo_id;
				auto tattoo_it = tattoos.find(selected_slot.tattoo_id);
				if (tattoo_it != tattoos.end()) {
					auto& fields = tattoo_it->second;
					if (ImGuiMCP::BeginTable("attributes", 3, table_flags)) {
						ImGuiMCP::TableSetupColumn("key", ImGuiMCP::ImGuiTableColumnFlags_WidthFixed);
						ImGuiMCP::TableSetupColumn("type", ImGuiMCP::ImGuiTableColumnFlags_WidthFixed);
						ImGuiMCP::TableSetupColumn("value");
						ImGuiMCP::TableHeadersRow();
						for (auto field_it = fields.begin(); field_it != fields.end(); ++field_it) {
							auto& field_name = field_it->first;
							auto& field_value = field_it->second;
							jvalue_type field_type = field_value.type;
							std::string type_name(jvalue_type_pretty_names[magic_enum::enum_index(field_type).value()]);
							ImGuiMCP::TableNextRow();
							ImGuiMCP::TableSetColumnIndex(0);
							ImGuiMCP::TextUnformatted(field_name.c_str());
							ImGuiMCP::TableSetColumnIndex(1);
							ImGuiMCP::TextUnformatted(type_name.c_str());
							ImGuiMCP::TableSetColumnIndex(2);
							auto field_def = field_db::find_editable_attribute(field_name, field_type); // for checking, if the field is editable
							auto field_value_string = jvalue_as_string(field_value);
							if (field_def.has_value()) {
								bool is_selected = false;
								if (selected_field_model->get_selected_field().has_value()) {
									is_selected = selected_field_model->get_selected_field().value().field_name == field_name;
									}
								if (ImGuiMCP::Selectable((field_value_string + "##" + field_name).c_str(), is_selected, ImGuiMCP::ImGuiSelectableFlags_SpanAllColumns)) {
									selected_field_model->set_selected_field(std::optional(field_in_tattoo_model_t::selection{ field_name, field_value, tattoo_id }));
									selected_field_model->set_selected_definition(field_def);
								}
							}
							else {
								ImGuiMCP::TextDisabled(field_value_string.c_str());
							}
						}
						// additional table row for adding new fields
						ImGuiMCP::TableNextRow();
						ImGuiMCP::TableSetColumnIndex(0);
						ImGuiMCP::TextUnformatted("[new]");
						ImGuiMCP::TableSetColumnIndex(1);
						ImGuiMCP::TextUnformatted("?");
						ImGuiMCP::TableSetColumnIndex(2);
						bool is_selected = false;
						if (selected_field_model->get_selected_field().has_value())
							is_selected = selected_field_model->get_selected_field().value().field_name == "[new]";
						if (ImGuiMCP::Selectable("?", is_selected, ImGuiMCP::ImGuiSelectableFlags_SpanAllColumns)) {
							selected_field_model->set_selected_field(std::optional(field_in_tattoo_model_t::selection{ "[new]", jvalue_t{}, tattoo_id }));
							selected_field_model->set_selected_definition(std::optional<field_db::field_definition>());  // will be filled in later
						}
					}
					ImGuiMCP::EndTable();
				}
			}
		}
		ImGuiMCP::PopID();
	}


	void combo_field_definition_selector_render(applied_tattoos_model_t* applied_tattoos_model, field_in_tattoo_model_t* selected_field_model) {

		ImGuiMCP::PushID("combo_field_definition_selector");
		if (selected_field_model->get_selected_field().has_value()) {
			auto& selected_field = selected_field_model->get_selected_field().value();
			if (applied_tattoos_model->tattoos().has_value()) {
				auto tattoo_it = applied_tattoos_model->tattoos().value().find(selected_field.tattoo_id);
				if (tattoo_it != applied_tattoos_model->tattoos().value().end()) {
					auto& fields = tattoo_it->second;
					if (selected_field.field_name == "[new]") {
						auto preview_value = std::string("<Select a field definition>");
						if (selected_field_model->get_selected_definition().has_value()) {
							preview_value = selected_field_model->get_selected_definition().value().name;
						}
						if (ImGuiMCP::BeginCombo("new field", preview_value.c_str(), ImGuiMCP::ImGuiComboFlags_PopupAlignLeft | ImGuiMCP::ImGuiComboFlags_WidthFitPreview | ImGuiMCP::ImGuiComboFlags_HeightLarge)) {
							for (auto& field_def : field_db::field_db) {
								if (!fields.contains(field_def.first) && field_def.second.editable) {
									bool is_selected = false;
									if (selected_field_model->get_selected_definition().has_value()) {
										is_selected = selected_field_model->get_selected_definition().value().name == field_def.first;
									}
									if (ImGuiMCP::Selectable(field_def.first.c_str(), is_selected)) {
										selected_field_model->set_selected_definition(std::optional(field_def.second));
									}
									if (is_selected)
										ImGuiMCP::SetItemDefaultFocus();
								}
								else {
									ImGuiMCP::TextDisabled(field_def.first.c_str());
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

	void group_field_editor_int_render(field_in_tattoo_model_t* selected_field_model, field_editor_int_model_t* field_editor_int_model) {
		ImGuiMCP::PushID(" group_field_int_editor");

		if (selected_field_model->get_selected_field().has_value() && selected_field_model->get_selected_definition().has_value()
			&& field_editor_int_model->get_buffer_address().has_value() && field_editor_int_model->get_input_method().has_value()) {
			auto preview_value = input_method_label_int(field_editor_int_model->get_input_method().value());
			if (ImGuiMCP::BeginCombo("input method", preview_value.second.data(), ImGuiMCP::ImGuiComboFlags_PopupAlignLeft)) {
				magic_enum::enum_for_each<input_method_int>([field_editor_int_model](auto val) {
					constexpr input_method_int method = val;
					const bool is_selected = field_editor_int_model->get_input_method().value() == method;
					if (ImGuiMCP::Selectable(input_method_label_int(method).second.data(), is_selected)) {
						field_editor_int_model->set_input_method(method);
					}
					if (is_selected)
						ImGuiMCP::SetItemDefaultFocus();
					});
				ImGuiMCP::EndCombo();
			}
			auto buffer = field_editor_int_model->get_buffer_address().value();
			auto method = field_editor_int_model->get_input_method().value();
			if (method == input_method_int::dec_fmt || method == input_method_int::hex_fmt) {
				ImGuiMCP::InputScalar("new value (with format string)", ImGuiMCP::ImGuiDataType_U32, buffer, NULL, NULL, input_method_int_formats[method]);
			}
			else if (method == input_method_int::color_pick_palette) {
				ImGuiMCP::ImVec4 color = ImGuiMCP::ColorConvertU32ToFloat4(ARGBtoABGR(*buffer));
				ImGuiMCP::BeginGroup(); // Lock X position
				ImGuiMCP::Text("Current");
				ImGuiMCP::ColorButton("##color button", color, ImGuiMCP::ImGuiColorEditFlags_NoPicker, ImGuiMCP::ImVec2(60, 40));
				ImGuiMCP::Separator();
				ImGuiMCP::Text("Palette");
				for (int n = 0; n < skyui_palette.size(); n++)
				{
					ImGuiMCP::PushID(n);
					if (n % (skyui_palette.size() / 4) != 0)
						ImGuiMCP::SameLine(0.0f, ImGuiMCP::GetStyle()->ItemSpacing.y);
					ImGuiMCP::ImGuiColorEditFlags palette_button_flags = ImGuiMCP::ImGuiColorEditFlags_NoAlpha | ImGuiMCP::ImGuiColorEditFlags_NoPicker | ImGuiMCP::ImGuiColorEditFlags_NoTooltip;
					if (ImGuiMCP::ColorButton("##palette", skyui_palette_vec4[n], palette_button_flags, ImGuiMCP::ImVec2(60, 60))) {
						*buffer = ABGRtoARGB(skyui_palette[n]);
					}
					ImGuiMCP::PopID();
				}
				ImGuiMCP::EndGroup();
			}
			else {
				ImGuiMCP::ImGuiColorEditFlags flags = ImGuiMCP::ImGuiColorEditFlags_NoAlpha | ImGuiMCP::ImGuiColorEditFlags_DisplayRGB | ImGuiMCP::ImGuiColorEditFlags_DisplayHSV |
					ImGuiMCP::ImGuiColorEditFlags_DisplayHex;
				ImGuiMCP::ImVec4 color = ImGuiMCP::ColorConvertU32ToFloat4(ARGBtoABGR(*buffer));
				if (method == input_method_int::color_pick_wheel)
					flags |= ImGuiMCP::ImGuiColorEditFlags_PickerHueWheel;
				else
					flags |= ImGuiMCP::ImGuiColorEditFlags_PickerHueBar;
				if (ImGuiMCP::ColorPicker3("new value (color picker)", (float*)&color, flags)) {
					*buffer = ABGRtoARGB(ImGuiMCP::ColorConvertFloat4ToU32(color));
				}
			}
		}
		ImGuiMCP::PopID();
	}
		
	void group_field_editor_float_render(field_in_tattoo_model_t* selected_field_model, field_editor_float_model_t* field_editor_float_model) {
		ImGuiMCP::PushID(" group_field_float_editor");

		if (selected_field_model->get_selected_field().has_value() && selected_field_model->get_selected_definition().has_value()
			&& field_editor_float_model->get_buffer_address().has_value() && field_editor_float_model->get_input_method().has_value()) {
			auto preview_value = input_method_label_float(field_editor_float_model->get_input_method().value());
			if (ImGuiMCP::BeginCombo("input method", preview_value.second.data(), ImGuiMCP::ImGuiComboFlags_PopupAlignLeft)) {
				magic_enum::enum_for_each<input_method_float>([field_editor_float_model](auto val) {
					constexpr input_method_float method = val;
					const bool is_selected = field_editor_float_model->get_input_method().value() == method;
					if (ImGuiMCP::Selectable(input_method_label_float(method).second.data(), is_selected)) {
						field_editor_float_model->set_input_method(method);
					}
					if (is_selected)
						ImGuiMCP::SetItemDefaultFocus();
					});
				ImGuiMCP::EndCombo();
			}
			auto buffer = field_editor_float_model->get_buffer_address().value();
			auto method = field_editor_float_model->get_input_method().value();
			if (method == input_method_float::dec_fmt || method == input_method_float::hex_fmt) {
				ImGuiMCP::InputFloat("new value (with format string)", buffer, 0.0f, 0.0f, input_method_float_formats[method]);
			}
			else {
				ImGuiMCP::SliderFloat("new value (with slider 0 to 1)", buffer, 0.0f, 1.0f, "%f");
			}
		}
		ImGuiMCP::PopID();
	}


	void group_field_editor_string_render(field_in_tattoo_model_t* selected_field_model, field_editor_string_model_t* field_editor_string_model) {
		ImGuiMCP::PushID(" group_field_string_editor");
		if (selected_field_model->get_selected_field().has_value() && selected_field_model->get_selected_definition().has_value()
			&& field_editor_string_model->get_buffer_address().has_value()) {
			auto buffer = field_editor_string_model->get_buffer_address().value();
			ImGuiMCP::InputText("input text", buffer->data(), buffer->size());
		}
		ImGuiMCP::PopID();
	}

	void  buttons_change_field(field_in_tattoo_model_t* selected_field_model, field_editor_int_model_t* field_editor_int_model,
		field_editor_float_model_t* field_editor_float_model, field_editor_string_model_t* field_editor_string_model) {
		// ImGuiMCP::PushID("buttons_change_field");
		if (selected_field_model->get_selected_field().has_value() && selected_field_model->get_selected_definition().has_value()
			&& (field_editor_int_model->get_buffer_address().has_value() || field_editor_float_model->get_buffer_address().has_value()
				|| field_editor_string_model->get_buffer_address().has_value())) {
			auto& field = selected_field_model->get_selected_field().value();
			auto& field_def = selected_field_model->get_selected_definition().value();

			bool is_new = field.field_name == "[new]";
			if (ImGuiMCP::Button("Save")) {
				//logger::info("Save button was pressed");
				if (!is_new)
					ImGuiMCP::OpenPopup("Change field");
				else
					ImGuiMCP::OpenPopup("Add field");
			}
			if (!is_new) {
				ImGuiMCP::SameLine();
				if (ImGuiMCP::Button("Remove")) {
					ImGuiMCP::OpenPopup("Remove field");
				}
			}
		}
		// ImGuiMCP::PopID();
	}

	void popup_change_or_add_field(field_in_tattoo_model_t* selected_field_model, field_editor_int_model_t* field_editor_int_model,
		field_editor_float_model_t* field_editor_float_model, field_editor_string_model_t* field_editor_string_model, actor_model_t* actor_model,
		selected_slot_model_t* selected_slot_model, ImGuiMCP::ImGuiID idSuccess, ImGuiMCP::ImGuiID idError) {

		if (selected_field_model->get_selected_field().has_value() && selected_field_model->get_selected_definition().has_value()
			&& actor_model->get_actor() && selected_slot_model->selected_slot().has_value()
			&& (field_editor_int_model->get_buffer_address().has_value() || field_editor_float_model->get_buffer_address().has_value()
				|| field_editor_string_model->get_buffer_address().has_value())) {

			auto& field = selected_field_model->get_selected_field().value();
			auto& field_def = selected_field_model->get_selected_definition().value();

			std::string field_name;
			std::string popup_title;
			if (field.field_name != "[new]") {
				field_name = field.field_name;
				popup_title = "Change field";
			}
			else {
				field_name = field_def.name;
				popup_title = "Add field";
			}

			int tattoo_id = field.tattoo_id;

			auto actor_label = actor_model->get_actor_label();
			auto& slot_info = selected_slot_model->selected_slot().value();

			ImGuiMCP::ImVec2 center = GetCenter(ImGuiMCP::GetMainViewport());
			ImGuiMCP::SetNextWindowPos(center, ImGuiMCP::ImGuiCond_Appearing, ImGuiMCP::ImVec2{ 0.5f, 0.5f });

			if (ImGuiMCP::BeginPopupModal(popup_title.c_str(), NULL, ImGuiMCP::ImGuiWindowFlags_AlwaysAutoResize))
			{
				auto text(
					std::format(
						"{} ?\n\n"
						"  Actor: {}\n"
						"  Slot: {}\n"
						"  Field: {}\n", popup_title, actor_label, slot_info.label, field_name)
				);
				ImGuiMCP::Text(text.c_str());
				if (ImGuiMCP::Button("OK", ImGuiMCP::ImVec2(120, 0))) {
					bool result = false;
					if (field_editor_int_model->get_buffer_address().has_value()) {
						int new_value = *field_editor_int_model->get_buffer_address().value();
						JMap::setInt(tattoo_id, field_name, new_value);
						result = JMap::hasKey(tattoo_id, field_name) && JMap::getInt(tattoo_id, field_name) == new_value;
					}
					else if (field_editor_float_model->get_buffer_address().has_value()) {
						float new_value = *field_editor_float_model->get_buffer_address().value();
						JMap::setFlt(tattoo_id, field_name, new_value);
						result = JMap::hasKey(tattoo_id, field_name) && JMap::getFlt(tattoo_id, field_name) == new_value;
					}
					else {
						auto new_value = field_editor_string_model->get_buffer_address().value();
						RE::BSFixedString papyrus_str(new_value->data());
						JMap::setStr(tattoo_id, field_name, papyrus_str);
						result = JMap::hasKey(tattoo_id, field_name) && JMap::getStr(tattoo_id, field_name) == papyrus_str; // Check if this was successful (RE::BSFixedString is a bit problematic)
					}
					ImGuiMCP::CloseCurrentPopup();
					if (result) 
						ImGuiMCP::OpenPopup(idSuccess);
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

	void popup_remove_field(field_in_tattoo_model_t* selected_field_model, actor_model_t* actor_model, selected_slot_model_t* selected_slot_model,
		ImGuiMCP::ImGuiID idSuccess, ImGuiMCP::ImGuiID idError) {

		if (selected_field_model->get_selected_field().has_value() && selected_field_model->get_selected_definition().has_value()
			&& actor_model->get_actor() && selected_slot_model->selected_slot().has_value()) {

			auto& field = selected_field_model->get_selected_field().value();
			auto& field_def = selected_field_model->get_selected_definition().value();

			std::string field_name = field.field_name;
			std::string popup_title("Remove field");
			int tattoo_id = field.tattoo_id;

			auto actor_label = actor_model->get_actor_label();
			auto& slot_info = selected_slot_model->selected_slot().value();

			ImGuiMCP::ImVec2 center = GetCenter(ImGuiMCP::GetMainViewport());
			ImGuiMCP::SetNextWindowPos(center, ImGuiMCP::ImGuiCond_Appearing, ImGuiMCP::ImVec2{ 0.5f, 0.5f });

			if (ImGuiMCP::BeginPopupModal(popup_title.c_str(), NULL, ImGuiMCP::ImGuiWindowFlags_AlwaysAutoResize))
			{
				auto text(
					std::format(
						"{} ?\n\n"
						"  Actor: {}\n"
						"  Slot: {}\n"
						"  Field: {}\n", popup_title, actor_label, slot_info.label, field_name)
				);
				ImGuiMCP::Text(text.c_str());
				if (ImGuiMCP::Button("OK", ImGuiMCP::ImVec2(120, 0))) {
					bool result = false;
					JMap::removeKey(tattoo_id, field_name);
					result = !JMap::hasKey(tattoo_id, field_name);
					ImGuiMCP::CloseCurrentPopup();
					if (result)
						ImGuiMCP::OpenPopup(idSuccess);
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

	void widget_field_editor_render() {
		//if (!ImGuiMCP::Begin("[SlaveTats] Field Editor", window_shown)) {
		//	ImGuiMCP::End();
		//	return;
		//}

		//std::thread t1
		//{
		//	[&] {

		static win_field_editor_models* models = new win_field_editor_models();
		
		ImGuiMCP::ImGuiID successPopupId;
		ImGuiMCP::ImGuiID errorPopupId;
		bool onSuccess = false;
		begin_confirmation_popups(&successPopupId, &errorPopupId, &onSuccess);
		if (onSuccess) {
			refresh_models(models->actor_model, models->actor_tattoos_model, models->nioverride_model);
		}

		ImGuiMCP::PushID("win_field_editor");

		slavetats_model_t::get_instance().refresh();

		combo_actor_selector_render(models->actor_model);

		// Show tattoo version of the selected actor
		if (!models->actor_tattoos_model->tattoo_version().empty()) {
			ImGuiMCP::SameLine();
			ImGuiMCP::Text("(v%s)", models->actor_tattoos_model->tattoo_version().c_str());
		}

		ImGuiMCP::SameLine();
		combo_area_selector_render(models->area_model);

		combo_slot_selector_render(false, models->slots_model, models->area_model, models->selected_slot_model);

		ImGuiMCP::ImGuiTableFlags table_flags = ImGuiMCP::ImGuiTableFlags_Resizable | ImGuiMCP::ImGuiTableFlags_Reorderable | ImGuiMCP::ImGuiTableFlags_Hideable |
			ImGuiMCP::ImGuiTableFlags_RowBg | ImGuiMCP::ImGuiTableFlags_BordersOuter | ImGuiMCP::ImGuiTableFlags_BordersV;

		table_field_selector_render(table_flags, models->actor_tattoos_model, models->selected_slot_model, models->field_in_tattoo_model);

		combo_field_definition_selector_render(models->actor_tattoos_model, models->field_in_tattoo_model);

		buttons_change_field(models->field_in_tattoo_model, models->field_editor_int_model, models->field_editor_float_model, models->field_editor_string_model);

		group_field_editor_int_render(models->field_in_tattoo_model, models->field_editor_int_model);
		group_field_editor_float_render(models->field_in_tattoo_model, models->field_editor_float_model);
		group_field_editor_string_render(models->field_in_tattoo_model, models->field_editor_string_model);

		popup_change_or_add_field(models->field_in_tattoo_model, models->field_editor_int_model, models->field_editor_float_model, models->field_editor_string_model, 
			models->actor_model, models->selected_slot_model, successPopupId, errorPopupId);
		popup_remove_field(models->field_in_tattoo_model, models->actor_model, models->selected_slot_model, successPopupId, errorPopupId);

		ImGuiMCP::PopID();

		//ImGuiMCP::End();

		//		}
		//};
		//t1.join();
	}

}
