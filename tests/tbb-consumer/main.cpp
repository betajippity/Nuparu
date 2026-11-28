#include <oneapi/tbb/parallel_for.h>
#include <oneapi/tbb/scalable_allocator.h>
#include <atomic>

int main() {
    std::atomic<int> count{0};
    oneapi::tbb::parallel_for(0, 1000, [&](int) { ++count; });
    void* memory = scalable_malloc(64);
    if (!memory) return 1;
    scalable_free(memory);
    return count == 1000 ? 0 : 1;
}
