#include <GL/glew.h>
#include <cpuinfo/cpuinfo.h>
#include <zmq.hpp>
#include <cstring>

#if !defined(GLEW_STATIC) || !defined(ZMQ_STATIC) || !defined(ZMQ_BUILD_DRAFT_API)
#error "Static GLEW and draft-enabled static ZeroMQ definitions must propagate to consumers"
#endif
#if CPPZMQ_VERSION_MAJOR != 4 || CPPZMQ_VERSION_MINOR != 11 || CPPZMQ_VERSION_PATCH != 0
#error "Expected cppzmq 4.11.0 headers"
#endif

int main() {
    const GLubyte* version = glewGetString(GLEW_VERSION);
    if (!version || std::strcmp(reinterpret_cast<const char*>(version), "2.3.1") != 0) return 1;
    if (!cpuinfo_initialize() || cpuinfo_get_processors_count() == 0) return 2;
    if (!zmq_has("draft") || zmq_has("curve") || zmq_has("WS") || zmq_has("WSS")) return 5;
    zmq::context_t context(1);
    zmq::socket_t sender(context, zmq::socket_type::pair);
    zmq::socket_t receiver(context, zmq::socket_type::pair);
    receiver.set(zmq::sockopt::rcvtimeo, 5000);
    sender.bind("inproc://nuparu-static-test");
    receiver.connect("inproc://nuparu-static-test");
    if (!sender.send(zmq::buffer("test", 4), zmq::send_flags::none)) return 3;
    zmq::message_t message;
    if (!receiver.recv(message, zmq::recv_flags::none) || message.size() != 4 ||
        std::memcmp(message.data(), "test", 4) != 0) return 4;
    return 0;
}
