#include "tattoo_field_db.h"
#include "UI.h"
//#include "window_field_editor.h"
//#include "window_inspector.h"
//#include "window_apply_remove.h"
#include "win_actor_editor.h"
#include "win_field_editor.h"
#include "win_inspector.h"

namespace slavetats_ui {
    
    //void __stdcall render_inspector() {
    //    bool window_shown;
    //    win_inspector_render(&window_shown);
    //}

    //void __stdcall render_apply_remove() {
    //    win_actor_editor_render();
    //}

    //void __stdcall render_field_editor() {
    //    bool window_shown = true;
    //    win_field_editor_render(&window_shown);
    //}

    /*
    void __stdcall render_test() {
        if (ImGuiMCP::Button("Open Window")) {
            logger::info("render_test #1: MCP_apply_remove_window->IsOpen = {}", (bool)MCP_apply_remove_window->IsOpen);
            MCP_apply_remove_window->IsOpen = true;
            logger::info("render_test #2: MCP_apply_remove_window->IsOpen = {}", (bool)MCP_apply_remove_window->IsOpen);
        }
    }
    */

    SKSEMenuFramework::Model::WindowInterface* MCP_inspector_window = nullptr;
    SKSEMenuFramework::Model::WindowInterface* MCP_field_editor_window = nullptr;
    void __stdcall render_main() {
        if (ImGuiMCP::Button("Inspector")) {
            MCP_inspector_window->IsOpen = true;
        }
        if (ImGuiMCP::Button("Field Editor")) {
            MCP_field_editor_window->IsOpen = true;
        }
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
            
            // 
            //SKSEMenuFramework::AddSectionItem("Apply/Remove Tattoo", render_test);
            //SKSEMenuFramework::AddWindow("Inspector", render_inspector);
            //SKSEMenuFramework::AddWindow("Field Editor", render_field_editor);

            /*
            logger::info("Looking for CatMenu...");

            auto result = CatMenu::RequestCatMenuAPI();
            if (result.index() == 0)
            {
                auto catmenu_api = std::get<0>(result);

                ImGuiMCP::SetCurrentContext(catmenu_api->GetContext());

                RE::BSString menu_name2{ "SlaveTats: Apply/Remove Tattoo" };
                catmenu_api->RegisterMenuDrawFunc(menu_name2, render_apply_remove);

                RE::BSString menu_name1{ "SlaveTats: Inspector" };
                catmenu_api->RegisterMenuDrawFunc(menu_name1, render_inspector);

                RE::BSString menu_name3{ "SlaveTats: Field Editor" };
                catmenu_api->RegisterMenuDrawFunc(menu_name3, render_field_editor);

                logger::info("CatMenu integration succeed!");
            }
            else {
                logger::warn("CatMenu integration failed! SlaveTatsGUI disabled. Error: {}", std::get<1>(result));
                return;
            }
            */
            
        }
    }
}
         


