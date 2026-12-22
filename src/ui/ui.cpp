#include "ui.h"
#include "camera.h"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include "types.h"
#include "renderer.h"
namespace UI
{
    float PANEL_WIDTH = 420.0f; // starting width of each side panel
    int MAX_LIGHTS_UI = 4;      // must match gl variable!                          !!!abstract this better later!!!

    // ai styling
    ImVec4 RGB(int r, int g, int b, float a = 1.0f)
    {
        return ImVec4(r / 255.0f, g / 255.0f, b / 255.0f, a);
    }

    void ApplyModernStyle()
    {
        ImGuiStyle &style = ImGui::GetStyle();

        // --- shape: rounded widgets, more breathing room
        style.WindowPadding = ImVec2(14.0f, 12.0f);  // window edge -> content
        style.FramePadding = ImVec2(8.0f, 5.0f);     // inside fields and buttons
        style.ItemSpacing = ImVec2(8.0f, 7.0f);      // between widgets
        style.ItemInnerSpacing = ImVec2(6.0f, 4.0f); // e.g. field -> its label
        style.IndentSpacing = 14.0f;
        style.ScrollbarSize = 12.0f;

        style.WindowRounding = 0.0f; // panels sit flush against the screen edges, keep them square
        style.ChildRounding = 6.0f;
        style.FrameRounding = 6.0f; // fields, buttons, checkboxes
        style.PopupRounding = 6.0f;
        style.GrabRounding = 6.0f; // slider handles
        style.TabRounding = 6.0f;
        style.ScrollbarRounding = 8.0f;

        style.WindowBorderSize = 1.0f;
        style.FrameBorderSize = 0.0f; // flat fields, no outline
        style.PopupBorderSize = 1.0f;
        style.WindowTitleAlign = ImVec2(0.0f, 0.5f); // title left, vertically centred

        // --- colours: dark neutral greys + one accent colour
        const ImVec4 bg = RGB(22, 24, 29);
        const ImVec4 panel = RGB(28, 31, 37);
        const ImVec4 field = RGB(40, 44, 52);
        const ImVec4 fieldHov = RGB(50, 55, 65);
        const ImVec4 fieldAct = RGB(58, 64, 76);
        const ImVec4 border = RGB(255, 255, 255, 0.07f);
        const ImVec4 text = RGB(225, 228, 234);
        const ImVec4 textDim = RGB(130, 136, 148);
        const ImVec4 accent = RGB(86, 140, 245);
        const ImVec4 accentHi = RGB(116, 162, 250);

        ImVec4 *c = style.Colors; // array with one entry per ImGuiCol_ value
        c[ImGuiCol_Text] = text;
        c[ImGuiCol_TextDisabled] = textDim;
        c[ImGuiCol_WindowBg] = panel;
        c[ImGuiCol_ChildBg] = panel;
        c[ImGuiCol_PopupBg] = bg;
        c[ImGuiCol_Border] = border;
        c[ImGuiCol_BorderShadow] = RGB(0, 0, 0, 0.0f);

        c[ImGuiCol_FrameBg] = field;
        c[ImGuiCol_FrameBgHovered] = fieldHov;
        c[ImGuiCol_FrameBgActive] = fieldAct;

        c[ImGuiCol_TitleBg] = bg;
        c[ImGuiCol_TitleBgActive] = bg;
        c[ImGuiCol_TitleBgCollapsed] = bg;
        c[ImGuiCol_MenuBarBg] = bg;

        c[ImGuiCol_ScrollbarBg] = RGB(0, 0, 0, 0.0f);
        c[ImGuiCol_ScrollbarGrab] = field;
        c[ImGuiCol_ScrollbarGrabHovered] = fieldHov;
        c[ImGuiCol_ScrollbarGrabActive] = fieldAct;

        c[ImGuiCol_CheckMark] = accent;
        c[ImGuiCol_SliderGrab] = accent;
        c[ImGuiCol_SliderGrabActive] = accentHi;

        c[ImGuiCol_Button] = field;
        c[ImGuiCol_ButtonHovered] = fieldHov;
        c[ImGuiCol_ButtonActive] = accent;

        // CollapsingHeader uses the Header colours: almost transparent, lighter on hover
        c[ImGuiCol_Header] = RGB(255, 255, 255, 0.05f);
        c[ImGuiCol_HeaderHovered] = RGB(255, 255, 255, 0.09f);
        c[ImGuiCol_HeaderActive] = RGB(255, 255, 255, 0.12f);

        c[ImGuiCol_Separator] = border;
        c[ImGuiCol_SeparatorHovered] = accent;
        c[ImGuiCol_SeparatorActive] = accentHi;
        c[ImGuiCol_ResizeGrip] = RGB(0, 0, 0, 0.0f); // hide the corner triangle
        c[ImGuiCol_ResizeGripHovered] = accent;
        c[ImGuiCol_ResizeGripActive] = accentHi;

        c[ImGuiCol_Tab] = field;
        c[ImGuiCol_TabHovered] = fieldHov;
        c[ImGuiCol_TabSelected] = fieldAct;
        c[ImGuiCol_DockingPreview] = RGB(86, 140, 245, 0.5f);

        c[ImGuiCol_TextSelectedBg] = RGB(86, 140, 245, 0.35f);
        c[ImGuiCol_NavCursor] = accent;
    }
    // ai styling

    void Init(GLFWwindow *window)
    {
        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        ImGui_ImplGlfw_InitForOpenGL(window, true);
        ImGui_ImplOpenGL3_Init("#version 330");

        ImGui::GetIO().ConfigFlags |= ImGuiConfigFlags_DockingEnable;
        ApplyModernStyle();
    }

    void BeginFrame()
    {
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();
    }

    void EndFrame()
    {
        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    }

    void Shutdown()
    {
        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplGlfw_Shutdown();
        ImGui::DestroyContext();
    }

    // left panel to contain settings from A1
    void DrawSettingsPanel(Camera &cam, std::vector<Light> &lights)
    {
        ImGui::SetNextWindowPos(ImVec2(10.0f, 10.0f), ImGuiCond_FirstUseEver);
        ImGui::SetNextWindowSize(ImVec2(420.0f, 0.0f), ImGuiCond_FirstUseEver);
        ImGui::Begin("Settings");

        if (ImGui::CollapsingHeader("Lights", ImGuiTreeNodeFlags_DefaultOpen))
        {
            for (int i = 0; i < (int)lights.size(); ++i)
            {
                ImGui::PushID(i);
                ImGui::ColorEdit3("Light colour", &lights[i].color.x);
                ImGui::PopID();
            }

            if ((int)lights.size() < MAX_LIGHTS_UI && ImGui::Button("Add light"))
                lights.push_back(Light());
            if (lights.size() > 1)
            {
                ImGui::SameLine();
                if (ImGui::Button("Remove last light"))
                    lights.pop_back();
            }
        }

        RenderSettings &settings = Renderer::GetRenderSettings();

        if (ImGui::CollapsingHeader("Rendering", ImGuiTreeNodeFlags_DefaultOpen))
        {
            ImGui::SeparatorText("1.1.2 Hidden surfaces");
            ImGui::Checkbox("Depth test", &settings.depthTest);
            ImGui::Checkbox("Reverse draw order", &settings.reverseDrawOrder);

            ImGui::SeparatorText("1.2 Solid wireframe");
            ImGui::Checkbox("Draw edges", &settings.wireframe);
            ImGui::Checkbox("Polygon offset on surface", &settings.polygonOffset);
            ImGui::SliderFloat("Offset factor", &settings.offsetFactor, 0.0f, 10.0f);
            ImGui::SliderFloat("Offset units", &settings.offsetUnits, 0.0f, 100.0f);
            ImGui::ColorEdit3("Edge colour", &settings.edgeColor.x);
        }
        
        if (ImGui::CollapsingHeader("Projection", ImGuiTreeNodeFlags_DefaultOpen))
        {
            int mode = (int)cam.mode; // set the starting val
            ImGui::RadioButton("Selected edges (l, r, b, t, n, f)", &mode, 0);
            ImGui::RadioButton("FOV, edges not selectable", &mode, 1);
            cam.mode = (ProjectionMode)mode; // assign it back

            if (cam.mode == ProjectionMode::CustomEdges)
            {
                ImGui::DragFloat("l", &cam.l, 0.001f);
                ImGui::DragFloat("r", &cam.r, 0.001f);
                ImGui::DragFloat("b", &cam.b, 0.001f);
                ImGui::DragFloat("t", &cam.t, 0.001f);

                if (ImGui::Button("Symmetric preset"))
                {
                    cam.l = -1.0f;
                    cam.r = 1.0f;
                    cam.b = -0.75f;
                    cam.t = 0.75f;
                }
                ImGui::SameLine();
                if (ImGui::Button("Asymmetric preset"))
                {
                    cam.l = -0.75f;
                    cam.r = 1.25f;
                    cam.b = -0.75f;
                    cam.t = 0.75f;
                }
            }
            else
            {
                ImGui::SliderFloat("FOV y (degrees)", &cam.fov_y, 1.0f, 170.0f);
                ImGui::DragFloat("Aspect", &cam.aspect, 0.01f, 0.1f, 4.0f);
            }

            ImGui::DragFloat("Near", &cam.n, 0.01f, 1.0f, 10.0f);
            ImGui::DragFloat("Far", &cam.f, 0.01f, 1.0f, 100.0f);

            // visualising the projection matrix (row, column)
            ImGui::Separator();
            ImGui::Text("Projection matrix");
            glm::mat4 P = cam.GetProjection();
            for (int row = 0; row < 4; ++row)
                ImGui::Text("%f %f %f %f", P[0][row], P[1][row], P[2][row], P[3][row]);
        }

        ImGui::End();
    }

    // right panel to act as hierarchy view (manually showing each "entity" as this is not defined yet)
    void DrawEntityListPanel(Camera &cam, std::vector<GameObject> &scene, std::vector<Light> &lights)
    {
        ImVec2 topRight(ImGui::GetMainViewport()->WorkSize.x - 10.0f, 10.0f);
        ImGui::SetNextWindowPos(topRight, ImGuiCond_FirstUseEver, ImVec2(1.0f, 0.0f));
        ImGui::SetNextWindowSize(ImVec2(420.0f, 0.0f), ImGuiCond_FirstUseEver);
        ImGui::Begin("Entity List");

        if (ImGui::CollapsingHeader("Camera", ImGuiTreeNodeFlags_DefaultOpen))
        {
            ImGui::DragFloat3("Eye", &cam.eye.x, 0.05f);
            ImGui::DragFloat3("Target", &cam.target.x, 0.05f);
            ImGui::DragFloat3("Up", &cam.up.x, 0.05f);
        }

        if (ImGui::CollapsingHeader("Lights", ImGuiTreeNodeFlags_DefaultOpen))
        {
            // AI fix to prevent imguiID warnings since light.0 and object.0 will have same ids
            ImGui::PushID("lights");
            for (int i = 0; i < (int)lights.size(); ++i)
            {
                ImGui::PushID(i);
                ImGui::Text("Light %d", i);
                ImGui::DragFloat3("Position", &lights[i].position.x, 0.05f);
                ImGui::PopID();
            }
            //
            ImGui::PopID();
        }

        if (ImGui::CollapsingHeader("Objects", ImGuiTreeNodeFlags_DefaultOpen))
        {
            ImGui::PushID("objects");
            for (int i = 0; i < (int)scene.size(); ++i)
            {
                ImGui::PushID(i);
                ImGui::Text("%s %d", scene[i].name.c_str(), i);
                ImGui::DragFloat3("Position", &scene[i].position.x, 0.05f);
                ImGui::PopID();
            }
            ImGui::PopID();
        }

        ImGui::End();
    }

    void DrawUI(Camera &camera, std::vector<GameObject> &scene, std::vector<Light> &lights)
    {

        ImGui::DockSpaceOverViewport(0, nullptr, ImGuiDockNodeFlags_PassthruCentralNode);

        DrawSettingsPanel(camera, lights);
        DrawEntityListPanel(camera, scene, lights);
    }
}