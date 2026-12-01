#include <imgui/imgui.h>
#include <imnodes/imnodes.h>
#include <rmsd/rmsd.h>
#include <sobol/sobol.h>
#include <cmath>

#if IMGUI_VERSION_NUM != 19310 || !defined(IMGUI_HAS_DOCK)
#error "Expected Dear ImGui 1.93.1 docking"
#endif

int main() {
    ImGui::CreateContext();
    ImNodes::CreateContext();
    if (ImGui::GetCurrentContext() == nullptr || ImNodes::GetCurrentContext() == nullptr) return 1;
    ImGuiIO& io = ImGui::GetIO();
    io.IniFilename = nullptr;
    io.DisplaySize = ImVec2(800, 600);
    io.DeltaTime = 1.0f / 60.0f;
    unsigned char* pixels;
    int width, height;
    io.Fonts->GetTexDataAsRGBA32(&pixels, &width, &height);
    if (!pixels || width <= 0 || height <= 0) return 4;
    for (int frame = 0; frame < 2; ++frame) {
        ImGui::NewFrame();
        ImGui::Begin("Node editor");
        ImNodes::BeginNodeEditor();
        ImNodes::BeginNode(1);
        ImNodes::BeginNodeTitleBar();
        ImGui::TextUnformatted("Source");
        ImNodes::EndNodeTitleBar();
        ImNodes::BeginOutputAttribute(11);
        ImGui::TextUnformatted("Output");
        ImNodes::EndOutputAttribute();
        ImNodes::EndNode();
        ImNodes::BeginNode(2);
        ImNodes::BeginInputAttribute(21);
        ImGui::TextUnformatted("Input");
        ImNodes::EndInputAttribute();
        ImNodes::EndNode();
        ImNodes::Link(1, 11, 21);
        ImNodes::EndNodeEditor();
        ImGui::End();
        ImGui::Render();
        if (!ImGui::GetDrawData() || !ImGui::GetDrawData()->Valid) return 5;
    }
    ImNodes::DestroyContext();
    ImGui::DestroyContext();
    double ref[3][3] = {{0,0,0}, {1,0,0}, {0,1,0}};
    double mov[3][3] = {{0,0,0}, {1,0,0}, {0,1,0}};
    double result = -1;
    fast_rmsd(ref, mov, 3, &result);
    if (std::fabs(result) > 1e-6) return 2;
    if (sobol::sample(0, 0) != 0.0f || sobol::sample(1, 0) != 0.5f) return 3;
    return 0;
}
