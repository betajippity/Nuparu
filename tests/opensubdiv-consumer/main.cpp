#include <opensubdiv/osd/tbbEvaluator.h>
#include <cmath>
#include <vector>
#ifdef OPENSUBDIV_HAS_PATCH_SHADER_SOURCE_GLSL
#include <opensubdiv/osd/glslPatchShaderSource.h>
#endif
#ifdef OPENSUBDIV_HAS_METAL
#include <opensubdiv/osd/mtlPatchShaderSource.h>
#endif

int main() {
    namespace Osd = OpenSubdiv::OPENSUBDIV_VERSION::Osd;
    const float src[] = {1.0f, 3.0f};
    const int count = 2048;
    std::vector<float> dst(count, 0.0f), weights(count * 2);
    std::vector<int> sizes(count, 2), offsets(count), indices(count * 2);
    for (int i = 0; i < count; ++i) {
        offsets[i] = 2 * i;
        indices[2 * i] = 0; indices[2 * i + 1] = 1;
        weights[2 * i] = 0.25f; weights[2 * i + 1] = 0.75f;
    }
    Osd::BufferDescriptor descriptor(0, 1, 1);
    bool ok = Osd::TbbEvaluator::EvalStencils(src, descriptor, dst.data(), descriptor,
        sizes.data(), offsets.data(), indices.data(), weights.data(), 0, count);
    if (!ok) return 1;
    for (float value : dst) if (std::fabs(value - 2.5f) >= 0.00001f) return 1;
#ifdef OPENSUBDIV_HAS_PATCH_SHADER_SOURCE_GLSL
    if (Osd::GLSLPatchShaderSource::GetCommonShaderSource().empty()) return 2;
#endif
#ifdef OPENSUBDIV_HAS_METAL
    if (Osd::MTLPatchShaderSource::GetCommonShaderSource().empty()) return 3;
#endif
    return 0;
}
