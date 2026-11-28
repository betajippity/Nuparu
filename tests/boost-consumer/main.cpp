#include <boost/filesystem/operations.hpp>
#include <boost/random/mersenne_twister.hpp>
#include <boost/random/uniform_real_distribution.hpp>
#include <boost/version.hpp>

int main() {
    if (BOOST_VERSION != 109200 || !boost::filesystem::exists(".")) return 1;
    boost::random::mt19937 first(123), second(123);
    boost::random::uniform_real_distribution<float> distribution(0.0f, 1.0f);
    for (int i = 0; i != 100; ++i) {
        float a = distribution(first), b = distribution(second);
        if (a != b || a < 0.0f || a >= 1.0f) return 1;
    }
    return 0;
}
