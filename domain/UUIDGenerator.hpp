#ifndef UUID_GENERATOR_HPP
#define UUID_GENERATOR_HPP

#include <atomic>
#include <iomanip>
#include <sstream>
#include <string>

using namespace std;

class UUIDGenerator {
public:
    static string generateUUID() {
        static atomic<unsigned long long> counter{1};
        unsigned long long val = counter.fetch_add(1, memory_order_relaxed);
        ostringstream oss;
        oss << "id-" << setw(6) << setfill('0') << val;
        return oss.str();
    }
};

#endif
