#include "ui.h"
#include "camera.h"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include "types.h"

namespace UI
{
    void Init(GLFWwindow *window)
    {
        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        ImGui_ImplGlfw_InitForOpenGL(window, true);
        ImGui_ImplOpenGL3_Init("#version 330");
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

    void DrawUI(Camera &cam, std::vector<GameObject> &scene)
    {
        ImGui::Begin("Editor");

        ImGui::Text("Camera Pose");
        ImGui::DragFloat3("Eye", &cam.eye.x, 0.05f);
        ImGui::DragFloat3("Target", &cam.target.x, 0.05f);
        ImGui::DragFloat3("Up", &cam.up.x, 0.05f);

        ImGui::Separator();

        ImGui::Text("Projection");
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

        ImGui::Separator();

        if (ImGui::CollapsingHeader("Object Positions"))
        {
            for (int i = 0; i < (int)scene.size(); ++i)
            {
                ImGui::PushID(i);
                ImGui::Text("%s %d", scene[i].name.c_str(), i);
                ImGui::DragFloat3("Position", &scene[i].position.x, 0.05f);
                ImGui::PopID();
            }
        }

        ImGui::End();
    }
}