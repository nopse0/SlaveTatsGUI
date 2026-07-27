#include "imgui_utils.h"
//#include "imgui.h"
#include "SKSEMenuFramework.h"

namespace slavetats_ui {

	void begin_confirmation_popups(ImGuiMCP::ImGuiID* successPopupId, ImGuiMCP::ImGuiID* errorPopupId, bool* onSuccess) {
		*successPopupId = ImGuiMCP::GetID("Success");
		if (ImGuiMCP::BeginPopupModal("Success", nullptr, ImGuiMCP::ImGuiWindowFlags_AlwaysAutoResize))
		{
			*onSuccess = false;
			ImGuiMCP::Text("Operation was successful.");
			if (ImGuiMCP::Button("Close", ImGuiMCP::ImVec2(120, 0))) {
				*onSuccess = true;
				ImGuiMCP::CloseCurrentPopup();
			}
			ImGuiMCP::EndPopup();
		}

		*errorPopupId = ImGuiMCP::GetID("Error");
		if (ImGuiMCP::BeginPopupModal("Error", nullptr, ImGuiMCP::ImGuiWindowFlags_AlwaysAutoResize))
		{
			ImGuiMCP::Text("Operation failed !!!");
			if (ImGuiMCP::Button("Close", ImGuiMCP::ImVec2(120, 0))) {
				ImGuiMCP::CloseCurrentPopup();
			}
			ImGuiMCP::EndPopup();
		}
	}

}
