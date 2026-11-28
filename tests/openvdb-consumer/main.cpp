#include <openvdb/openvdb.h>
#include <openvdb/io/File.h>
#include <openvdb/io/Compression.h>
#include <nanovdb/NanoVDB.h>
#include <nanovdb_blosc.h>
#include <array>
#include <cstring>

int main(int argc, char** argv) {
    openvdb::initialize();
    auto grid = openvdb::FloatGrid::create(0.0f);
    grid->setName("density");
    for (int i = 0; i < 512; ++i) grid->tree().setValue(openvdb::Coord(i, i % 7, i % 11), float(i));
    openvdb::GridPtrVec grids{grid};
    openvdb::io::File output("compressed.vdb");
    output.setCompression(openvdb::io::COMPRESS_BLOSC | openvdb::io::COMPRESS_ACTIVE_MASK);
    output.write(grids);
    output.close();
    // An optional fixture permits checking files produced by older OpenVDBs.
    openvdb::io::File input(argc > 1 ? argv[1] : "compressed.vdb");
    input.open();
    auto loaded = openvdb::gridPtrCast<openvdb::FloatGrid>(input.readGrid("density"));
    if (!loaded) return 1;
    for (int i = 0; i < 512; ++i) {
        if (loaded->tree().getValue(openvdb::Coord(i, i % 7, i % 11)) != float(i)) return 2;
    }
    input.close();
    nanovdb::Coord coordinate(1, 2, 3);
    if (coordinate[1] != 2) return 3;
    std::array<int, 256> values{}, decoded{};
    for (int i = 0; i < 256; ++i) values[i] = i % 7;
    std::array<char, sizeof(values) + NANOVDB_BLOSC_MAX_OVERHEAD> compressed{};
    int size = nanovdb_blosc_compress_ctx(5, 1, sizeof(int), sizeof(values), values.data(),
        compressed.data(), compressed.size(), NANOVDB_BLOSC_LZ4_COMPNAME, 0, 1);
    if (size <= 0 || nanovdb_blosc_decompress_ctx(compressed.data(), decoded.data(), sizeof(decoded), 1) != sizeof(decoded) ||
        std::memcmp(values.data(), decoded.data(), sizeof(values)) != 0) return 4;
    return 0;
}
