#include <OpenEXR/ImfRgbaFile.h>
#include <GLFW/glfw3.h>
#include <json/json.h>
#include <zlib.h>

#include <cstring>
#include <vector>

int main() {
    if (std::strcmp(ZLIB_VERSION, "1.4") != 0 || std::strcmp(zlibVersion(), "1.4") != 0) return 3;
    int glfwMajor, glfwMinor, glfwRevision;
    glfwGetVersion(&glfwMajor, &glfwMinor, &glfwRevision);
    if (glfwMajor != 3 || glfwMinor != 5 || glfwRevision != 1 ||
        std::strcmp(Json::version(), "1.9.8") != 0) return 4;
    const char original[] = "Nuparu dependency package round trip";
    unsigned char compressed[128], restored[128];
    uLongf compressedSize = sizeof(compressed), restoredSize = sizeof(restored);
    if (compress(compressed, &compressedSize, reinterpret_cast<const Bytef*>(original), sizeof(original)) != Z_OK ||
        uncompress(restored, &restoredSize, compressed, compressedSize) != Z_OK ||
        restoredSize != sizeof(original) || std::memcmp(original, restored, sizeof(original)) != 0) {
        return 1;
    }

    constexpr int width = 64, height = 64;
    std::vector<Imf::Rgba> written(width * height), read(width * height);
    for (int i = 0; i < width * height; ++i)
        written[i] = Imf::Rgba(float(i % 8) / 8, 0.5f, 1.0f, 1.0f);
    for (const auto compression : {Imf::ZIP_COMPRESSION, Imf::ZSTD_COMPRESSION, Imf::HTJ2K32_COMPRESSION}) {
        {
            Imf::RgbaOutputFile output("roundtrip.exr", width, height, Imf::WRITE_RGBA,
                1.0f, Imath::V2f(0, 0), 1.0f, Imf::INCREASING_Y, compression);
            output.setFrameBuffer(written.data(), 1, width);
            output.writePixels(height);
        }
        Imf::RgbaInputFile input("roundtrip.exr");
        input.setFrameBuffer(read.data(), 1, width);
        input.readPixels(0, height - 1);
        for (int i = 0; i < width * height; ++i) {
            if (written[i].r != read[i].r || written[i].g != read[i].g ||
                written[i].b != read[i].b || written[i].a != read[i].a) return 2;
        }
    }
    return 0;
}
