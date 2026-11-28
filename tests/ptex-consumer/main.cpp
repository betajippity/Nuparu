#include <Ptexture.h>
#include <cmath>

int main(int argc, char** argv) {
    Ptex::String error;
    PtexWriter* writer = PtexWriter::open("test.ptx", Ptex::mt_quad, Ptex::dt_float, 1, -1, 1, error);
    if (!writer) return 1;
    const float pixels[] = {0.1f, 0.2f, 0.3f, 0.4f};
    writer->writeFace(0, Ptex::FaceInfo(Ptex::Res(1, 1)), pixels);
    bool ok = writer->close(error);
    writer->release();
    if (!ok) return 2;
    // An optional fixture permits checking files produced by older Ptex builds.
    PtexTexture* texture = PtexTexture::open(argc > 1 ? argv[1] : "test.ptx", error);
    if (!texture) return 3;
    float pixel = 0.0f;
    texture->getPixel(0, 1, 1, &pixel, 0, 1);
    texture->release();
    return std::fabs(pixel - 0.4f) < 0.0001f ? 0 : 4;
}
