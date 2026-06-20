#ifndef DH_UTILS_HPP
#define DH_UTILS_HPP

#include <cstdint>
#include <string>
#include <utility>
#include <windows.h>
#include <vector>
#include <algorithm>

class DHUtils {
public:
    static uint64_t mulmod(uint64_t a, uint64_t b, uint64_t mod);
    static uint64_t modPow(uint64_t base, uint64_t exp, uint64_t mod);

    static bool isPrime(uint64_t n);

    static uint64_t randomInRange(uint64_t min, uint64_t max);

    static uint64_t generatePrime();

    static bool isPrimitiveRoot(uint64_t g, uint64_t p);
    static uint64_t findPrimitiveRoot(uint64_t p);
    static uint64_t generatePrimitiveRoot(uint64_t p);
    static std::vector<uint64_t> getPrimeFactors(uint64_t n);
    static uint64_t gcd(uint64_t a, uint64_t b);
};


#endif