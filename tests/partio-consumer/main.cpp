#include <partio/Partio.h>
#include <cmath>
#include <fstream>

int main() {
    Partio::ParticlesDataMutable* particles = Partio::create();
    auto position = particles->addAttribute("position", Partio::VECTOR, 3);
    auto id = particles->addAttribute("id", Partio::INT, 1);
    for (int i = 0; i < 3; ++i) {
        auto index = particles->addParticle();
        float* p = particles->dataWrite<float>(position, index);
        p[0] = float(i); p[1] = float(i) + 0.5f; p[2] = -float(i);
        *particles->dataWrite<int>(id, index) = 100 + i;
    }
    Partio::write("particles.bgeo.gz", *particles);
    particles->release();
    std::ifstream input("particles.bgeo.gz", std::ios::binary);
    unsigned char magic[2] = {};
    input.read(reinterpret_cast<char*>(magic), 2);
    if (!input || magic[0] != 0x1f || magic[1] != 0x8b) return 1;
    input.close();
    auto* loaded = Partio::read("particles.bgeo.gz");
    if (!loaded) return 2;
    bool valid = loaded->numParticles() == 3 &&
        loaded->attributeInfo("position", position) && loaded->attributeInfo("id", id) &&
        position.type == Partio::VECTOR && position.count == 3 && id.type == Partio::INT;
    for (int i = 0; valid && i < 3; ++i) {
        const float* p = loaded->data<float>(position, i);
        valid = std::fabs(p[0] - float(i)) < 1e-6f &&
                std::fabs(p[1] - float(i) - 0.5f) < 1e-6f &&
                std::fabs(p[2] + float(i)) < 1e-6f && *loaded->data<int>(id, i) == 100 + i;
    }
    loaded->release();
    return valid ? 0 : 3;
}
