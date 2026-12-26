#include "tattoo_field_db.h"
#include "UI.h"
#include "nioverride.h"
#include "win_actor_editor.h"
#include "win_field_editor.h"
#include "win_inspector.h"
#include "win_shader.h"

namespace slavetats_ui {

    SKSEMenuFramework::Model::WindowInterface* MCP_inspector_window = nullptr;
    SKSEMenuFramework::Model::WindowInterface* MCP_field_editor_window = nullptr;
    SKSEMenuFramework::Model::WindowInterface* MCP_shader_1st_window = nullptr;
    SKSEMenuFramework::Model::WindowInterface* MCP_shader_3rd_window = nullptr;

    void __stdcall render_main() {
        auto toggle_button = [](const char* label, std::atomic<bool>& is_open) {
            const bool was_open = is_open.load();
            if (was_open) {
                ImGuiMCP::PushStyleColor(
                    ImGuiMCP::ImGuiCol_Button,
                    *ImGuiMCP::GetStyleColorVec4(ImGuiMCP::ImGuiCol_ButtonActive)
                );
            }

            if (ImGuiMCP::Button(label)) {
                is_open.store(!was_open);
            }

            if (was_open) {
                ImGuiMCP::PopStyleColor();
            }
            };

        toggle_button("Inspector", MCP_inspector_window->IsOpen);
        ImGuiMCP::SameLine();
        toggle_button("Field Editor", MCP_field_editor_window->IsOpen);
        if (slavetats_ng::skee::override_interface) {
            ImGuiMCP::SameLine();
            toggle_button("Shader Props (3rd)", MCP_shader_3rd_window->IsOpen);
            ImGuiMCP::SameLine();
            toggle_button("Shader Props (1st)", MCP_shader_1st_window->IsOpen);
        }

        ImGuiMCP::Separator();
        widget_actor_editor_render();
    }

    void win_inspector_render() {
        bool open = ImGuiMCP::Begin("[SlaveTats] Inspector", nullptr,
            ImGuiMCP::ImGuiWindowFlags_MenuBar | ImGuiMCP::ImGuiWindowFlags_NoCollapse | ImGuiMCP::ImGuiWindowFlags_NoTitleBar);
        if (open) {
            if (ImGuiMCP::BeginMenuBar()) {
                ImGuiMCP::Text("[SlaveTats] Inspector");
                float barWidth = ImGuiMCP::GetWindowWidth();
                float barHeight = ImGuiMCP::GetFrameHeight();
                float textWidth = ImGuiMCP::CalcTextSize("[SlaveTats] Inspector").x;

                float closeButtonSize = barHeight;
                float padding = ImGuiMCP::GetStyle()->ItemSpacing.x;

                float closeButtonPos = barWidth - closeButtonSize - padding;
                ImGuiMCP::SameLine(closeButtonPos);
                ImGuiMCP::PushStyleVar(ImGuiMCP::ImGuiStyleVar_FramePadding, ImGuiMCP::ImVec2(0, 0));
                if (ImGuiMCP::Button("X", ImGuiMCP::ImVec2(closeButtonSize, closeButtonSize))) {
                    MCP_inspector_window->IsOpen = false;
                }
                ImGuiMCP::PopStyleVar();
                ImGuiMCP::EndMenuBar();
            }

            widget_inspector_render();
        }
        ImGuiMCP::End();
    }

    void win_field_editor_render() {
        bool open = ImGuiMCP::Begin("[SlaveTats] Field Editor", nullptr,
            ImGuiMCP::ImGuiWindowFlags_MenuBar | ImGuiMCP::ImGuiWindowFlags_NoCollapse | ImGuiMCP::ImGuiWindowFlags_NoTitleBar);
        if (open) {
            if (ImGuiMCP::BeginMenuBar()) {
                ImGuiMCP::Text("[SlaveTats] Field Editor");
                float barWidth = ImGuiMCP::GetWindowWidth();
                float barHeight = ImGuiMCP::GetFrameHeight();
                float textWidth = ImGuiMCP::CalcTextSize("[SlaveTats] Field Editor").x;

                float closeButtonSize = barHeight;
                float padding = ImGuiMCP::GetStyle()->ItemSpacing.x;

                float closeButtonPos = barWidth - closeButtonSize - padding;
                ImGuiMCP::SameLine(closeButtonPos);
                ImGuiMCP::PushStyleVar(ImGuiMCP::ImGuiStyleVar_FramePadding, ImGuiMCP::ImVec2(0, 0));
                if (ImGuiMCP::Button("X", ImGuiMCP::ImVec2(closeButtonSize, closeButtonSize))) {
                    MCP_field_editor_window->IsOpen = false;
                }
                ImGuiMCP::PopStyleVar();
                ImGuiMCP::EndMenuBar();
            }

            widget_field_editor_render();
        }
        ImGuiMCP::End();
    }

    void win_shader_1st_render() {
        bool open = ImGuiMCP::Begin("[SlaveTats] Shader Props (1st)", nullptr,
            ImGuiMCP::ImGuiWindowFlags_MenuBar | ImGuiMCP::ImGuiWindowFlags_NoCollapse | ImGuiMCP::ImGuiWindowFlags_NoTitleBar);
        if (open) {
            if (ImGuiMCP::BeginMenuBar()) {
                ImGuiMCP::Text("[SlaveTats] Shader Props");
                float barWidth = ImGuiMCP::GetWindowWidth();
                float barHeight = ImGuiMCP::GetFrameHeight();
                float textWidth = ImGuiMCP::CalcTextSize("[SlaveTats] Shader Props").x;

                float closeButtonSize = barHeight;
                float padding = ImGuiMCP::GetStyle()->ItemSpacing.x;

                float closeButtonPos = barWidth - closeButtonSize - padding;
                ImGuiMCP::SameLine(closeButtonPos);
                ImGuiMCP::PushStyleVar(ImGuiMCP::ImGuiStyleVar_FramePadding, ImGuiMCP::ImVec2(0, 0));
                if (ImGuiMCP::Button("X", ImGuiMCP::ImVec2(closeButtonSize, closeButtonSize))) {
                    MCP_shader_1st_window->IsOpen = false;
                }
                ImGuiMCP::PopStyleVar();
                ImGuiMCP::EndMenuBar();
            }

            widget_shader_1st_render();
        }
        ImGuiMCP::End();
    }

    void win_shader_3rd_render() {
        bool open = ImGuiMCP::Begin("[SlaveTats] Shader Props (3rd)", nullptr,
            ImGuiMCP::ImGuiWindowFlags_MenuBar | ImGuiMCP::ImGuiWindowFlags_NoCollapse | ImGuiMCP::ImGuiWindowFlags_NoTitleBar);
        if (open) {
            if (ImGuiMCP::BeginMenuBar()) {
                ImGuiMCP::Text("[SlaveTats] Shader Props");
                float barWidth = ImGuiMCP::GetWindowWidth();
                float barHeight = ImGuiMCP::GetFrameHeight();
                float textWidth = ImGuiMCP::CalcTextSize("[SlaveTats] Shader Props").x;

                float closeButtonSize = barHeight;
                float padding = ImGuiMCP::GetStyle()->ItemSpacing.x;

                float closeButtonPos = barWidth - closeButtonSize - padding;
                ImGuiMCP::SameLine(closeButtonPos);
                ImGuiMCP::PushStyleVar(ImGuiMCP::ImGuiStyleVar_FramePadding, ImGuiMCP::ImVec2(0, 0));
                if (ImGuiMCP::Button("X", ImGuiMCP::ImVec2(closeButtonSize, closeButtonSize))) {
                    MCP_shader_3rd_window->IsOpen = false;
                }
                ImGuiMCP::PopStyleVar();
                ImGuiMCP::EndMenuBar();
            }

            widget_shader_3rd_render();
        }
        ImGuiMCP::End();
    }

    namespace  SlaveTatsUI {

        void initialize() {
            field_db::load_field_db();

            if (!SKSEMenuFramework::IsInstalled()) {
                return;
            }

            SKSEMenuFramework::SetSection("SlaveTats");
            SKSEMenuFramework::AddSectionItem("SlaveTats", render_main);
            MCP_inspector_window = SKSEMenuFramework::AddWindow(win_inspector_render);
            MCP_field_editor_window = SKSEMenuFramework::AddWindow(win_field_editor_render);
            MCP_shader_1st_window = SKSEMenuFramework::AddWindow(win_shader_1st_render);
            MCP_shader_3rd_window = SKSEMenuFramework::AddWindow(win_shader_3rd_render);
        }
    }
}

