#define ASIO_STANDALONE
#include <asio.hpp>
#include <glm/glm.hpp>
#include <cereal/archives/json.hpp>
#include <cereal/types/memory.hpp>
#include <tinyformat/tinyformat.h>
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image/stb_image.h>
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include <stb_image/stb_image_write.h>
#include <cstring>
#include <memory>
#include <sstream>

#if GLM_VERSION_MAJOR != 1 || GLM_VERSION_MINOR != 0 || GLM_VERSION_PATCH != 3
#error "Expected GLM 1.0.3 headers"
#endif

#if ASIO_VERSION != 103802
#error "Expected standalone Asio 1.38.2 headers"
#endif

int main() {
    glm::mat4 matrix(1.0f);
    if ((matrix * glm::vec4(1, 2, 3, 1)).y != 2.0f) return 1;
    if (tfm::format("%s %d", "value", 42) != "value 42") return 2;

    const long long inputSigned = -1234567890123LL;
    const unsigned long long inputUnsigned = 1234567890123ULL;
    auto inputPtr = std::make_shared<int>(42);
    std::stringstream stream;
    {
        cereal::JSONOutputArchive archive(stream);
        archive(CEREAL_NVP(inputSigned), CEREAL_NVP(inputUnsigned), CEREAL_NVP(inputPtr));
    }
    long long outputSigned = 0;
    unsigned long long outputUnsigned = 0;
    std::shared_ptr<int> outputPtr;
    {
        cereal::JSONInputArchive archive(stream);
        archive(outputSigned, outputUnsigned, outputPtr);
    }
    if (outputSigned != inputSigned || outputUnsigned != inputUnsigned || !outputPtr || *outputPtr != 42) return 3;

    const unsigned char pixels[] = {255, 0, 10, 0, 128, 255};
    if (!stbi_write_png("headers-test.png", 2, 1, 3, pixels, 6)) return 4;
    int width = 0, height = 0, channels = 0;
    unsigned char* image = stbi_load("headers-test.png", &width, &height, &channels, 3);
    bool ok = image && width == 2 && height == 1 && std::memcmp(image, pixels, sizeof(pixels)) == 0;
    stbi_image_free(image);
    int asioRan = 0;
    asio::io_context ioContext;
    asio::post(ioContext, [&]() { asioRan = 1; });
    ioContext.run();
    if (asioRan != 1) return 6;

    return ok ? 0 : 5;
}
