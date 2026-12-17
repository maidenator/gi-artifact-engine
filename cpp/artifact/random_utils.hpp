#pragma once
#include <cstdint>
#include <cassert>

namespace rng {
class Xoshiro256 {
    private:
        // The 256-bit state is stored as four random 64-bit integers
        uint64_t s[4];

        // Bitwise left rotation helper
        static inline uint64_t rotateLeft(const uint64_t x, int k) {
            return (x << k) | (x >> (64 - k));
        }

        static constexpr uint64_t GOLDEN_RATIO_CONST = 0x9e3779b97f4a7c15ULL;
        static constexpr uint64_t MIXER_MULTIPLIER_1 = 0xbf58476d1ce4e5b9ULL;
        static constexpr uint64_t MIXER_MULTIPLIER_2 = 0x94d049bb133111ebULL;

    public:
        explicit Xoshiro256(uint64_t seed) {
            /*
                Mini SplitMix64 generator to expand a single seed
                into 4 healthy, non-zero state values
            */
            uint64_t state = seed;
            for (int i = 0; i < 4; ++i) {
                state += GOLDEN_RATIO_CONST;
                uint64_t z = state;
                z = (z ^ (z >> 30)) * MIXER_MULTIPLIER_1;
                z = (z ^ (z >> 27)) * MIXER_MULTIPLIER_2;

                s[i] = z ^ (z >> 31);
            }
        }

        inline uint64_t operator() () {
            // 1. Generate the output value by mixing state elements
            const uint64_t result = rotateLeft(s[1]  * 5, 7) * 9;

            // 2. Shift and scramble the 256 bit vector
            const uint64_t t = s[1] << 17;

            s[2] ^= s[0];
            s[3] ^= s[1];
            s[1] ^= s[2];
            s[0] ^= s[3];

            s[2] ^= t;
            s[3] = rotateLeft(s[3], 45);

            return result;
        }
};

/**
 * Generates a random integer in the range [0, bound - 1] without modulo bias.
 * Uses Lemire's method: multiplying the 64-bit random value by the bound
 * and keeping the high 64 bits maps the output evenly onto the range.
 * A rejection step removes the few values that would otherwise be overrepresented.
 *
 * @param bound upper limit (exclusive) for the random number
 * @param rng the Xoshiro256 random engine
 */
inline uint32_t fastUniform(uint32_t bound, Xoshiro256 &rng) {
    assert(bound > 0 && "Bound must be a positive integer");

    uint64_t ubound = static_cast<uint64_t>(bound);
    uint64_t x = rng();

    // Prevents overflow from the 64-bit rng output
    __uint128_t m = static_cast<__uint128_t>(x) * ubound;
    uint64_t l = static_cast<uint64_t>(m);

        if (l < ubound) {
            uint64_t threshold = -ubound % ubound;
            while (l < threshold) {
                x = rng();
                m = static_cast<__uint128_t>(x) * ubound;
                l = static_cast<uint64_t>(m);
            }
        }

    return static_cast<uint32_t>(m >> 64);
}

/**
 * Wraps fastUniform into a function that generates a random number between:
 * @param min lower bound for the random number
 * @param max upper bound for the random number
 *
 * @param rng the xoshiro256 random engine
 */
inline uint32_t fastUniformRange(uint32_t min, uint32_t max, Xoshiro256 &rng) {
    assert(min <= max && "Minimum must be less than or equal to maximum");

    uint32_t span = max - min;
    // This should happen only when someone calls this function with 0 and UINT32_MAX
    if (span == UINT32_MAX) {
        return static_cast<uint32_t>(rng() >> 32);
    }

    return min + fastUniform(span + 1, rng);
}

/**
 * Generates a uniformly-distributed random double in the interval [0, 1).
 * This is useful for probabilistic algorithms and sampling.
 *
 * @param rng the xoshiro256 random engine
 * @return a floating point number in [0.0, 1.0)
 */
inline double fastUniformDouble(Xoshiro256 &rng) {
    // This should shut up the compiler
    return static_cast<double>(rng() >> 11) * 0x1.0p-53;
}
} // namespace rng
