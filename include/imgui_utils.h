#pragma once

// #include "imgui.h"
#include "SKSEMenuFramework.h"

namespace slavetats_ui {
	void begin_confirmation_popups(ImGuiMCP::ImGuiID* successPopupId, ImGuiMCP::ImGuiID* errorPopupId, bool* onSuccess);

	inline constexpr uint32_t ABGRtoARGB(uint32_t abgr) {
		uint32_t rgb = abgr & 0xff;
		rgb = (rgb << 8) | ((abgr >> 8) & 0xff);
		rgb = (rgb << 8) | ((abgr >> 16) & 0xff);
		return rgb | (abgr & 0xff000000);
	}

	inline constexpr uint32_t ARGBtoABGR(uint32_t argb) {
		return ABGRtoARGB(argb); // same algorithm
	}

	// GetCenter is not defined in SKSEMenuFramework, so we define it here
	inline ImGuiMCP::ImVec2 GetCenter(const ImGuiMCP::ImGuiViewport* v) { return ImGuiMCP::ImVec2(v->Pos.x + v->Size.x * 0.5f, v->Pos.y + v->Size.y * 0.5f); }

}

