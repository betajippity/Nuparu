#include <imgui/imgui.h>
#include <imnodes/imnodes.h>
#include <rmsd/rmsd.h>
#include <sobol/sobol.h>
#include <cmath>

int main() {
    ImGui::CreateContext();
    ImNodes::CreateContext();
    if (ImGui::GetCurrentContext() == nullptr || ImNodes::GetCurrentContext() == nullptr) return 1;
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
