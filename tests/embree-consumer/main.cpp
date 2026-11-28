#include <embree4/rtcore.h>
#include <iostream>

int main() {
    static_assert(RTC_MAX_INSTANCE_LEVEL_COUNT == 16, "Expected 16 instance levels");
    RTCDevice device = rtcNewDevice(nullptr);
    if (!device) return 1;
    RTCScene scene = rtcNewScene(device);
    RTCGeometry triangle = rtcNewGeometry(device, RTC_GEOMETRY_TYPE_TRIANGLE);
    struct Vertex { float x, y, z; };
    struct Triangle { unsigned a, b, c; };
    auto* vertices = static_cast<Vertex*>(rtcSetNewGeometryBuffer(triangle, RTC_BUFFER_TYPE_VERTEX, 0,
        RTC_FORMAT_FLOAT3, sizeof(Vertex), 3));
    auto* indices = static_cast<Triangle*>(rtcSetNewGeometryBuffer(triangle, RTC_BUFFER_TYPE_INDEX, 0,
        RTC_FORMAT_UINT3, sizeof(Triangle), 1));
    if (!vertices || !indices) return 2;
    vertices[0] = {-1.0f, -1.0f, 0.0f}; vertices[1] = {1.0f, -1.0f, 0.0f};
    vertices[2] = {0.0f, 1.0f, 0.0f}; indices[0] = {0, 1, 2};
    rtcCommitGeometry(triangle);
    rtcAttachGeometry(scene, triangle);
    rtcReleaseGeometry(triangle);
    rtcCommitScene(scene);
    const float identity[] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
    for (int i = 0; i < RTC_MAX_INSTANCE_LEVEL_COUNT; ++i) {
        RTCScene parent = rtcNewScene(device);
        RTCGeometry instance = rtcNewGeometry(device, RTC_GEOMETRY_TYPE_INSTANCE);
        rtcSetGeometryInstancedScene(instance, scene);
        rtcSetGeometryTransform(instance, 0, RTC_FORMAT_FLOAT4X4_COLUMN_MAJOR, identity);
        rtcCommitGeometry(instance);
        rtcAttachGeometry(parent, instance);
        rtcReleaseGeometry(instance);
        rtcCommitScene(parent);
        rtcReleaseScene(scene);
        scene = parent;
    }
    RTCRayHit ray{};
    ray.ray.org_z = -1.0f; ray.ray.dir_z = 1.0f; ray.ray.tfar = 100.0f;
    ray.ray.mask = ~0u; ray.hit.geomID = RTC_INVALID_GEOMETRY_ID;
    for (unsigned& id : ray.hit.instID) id = RTC_INVALID_GEOMETRY_ID;
    rtcIntersect1(scene, &ray);
    bool success = ray.hit.geomID != RTC_INVALID_GEOMETRY_ID && rtcGetDeviceError(device) == RTC_ERROR_NONE;
    for (unsigned id : ray.hit.instID) success = success && id != RTC_INVALID_GEOMETRY_ID;
    rtcReleaseScene(scene);
    rtcReleaseDevice(device);
    if (!success) std::cerr << "Expected a triangle hit through 16 nested instances\n";
    return success ? 0 : 3;
}
