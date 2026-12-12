#include <GL/glew.h>
#include <cpuinfo/cpuinfo.h>
#include <cstring>

#if !defined(GLEW_STATIC)
#error "Static GLEW definition must propagate to consumers"
#endif

int main() {
    const GLubyte* version = glewGetString(GLEW_VERSION);
    if (!version || std::strcmp(reinterpret_cast<const char*>(version), "2.3.1") != 0) return 1;
    if (!cpuinfo_initialize() || cpuinfo_get_processors_count() == 0) return 2;
    return 0;
}
