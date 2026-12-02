
#ifndef PERMUTATIONS_DISORDER_FUNCTIONS_H
#define PERMUTATIONS_DISORDER_FUNCTIONS_H
#include <iostream>
#include <unordered_map>
#include <algorithm>
#include <generator>
#include <chrono>
#include <filesystem>
#include <format>
#include <thread>
#include <random>
#include <future>
#include <cstdint>
// Boost is optional, if it's not installed on the system just cap n at 20 to avoid uint64_t overflow
#if defined(__has_include)
    #if __has_include(<boost/multiprecision/cpp_int.hpp>) && \
        __has_include(<boost/random.hpp>) && \
        __has_include(<boost/multiprecision/cpp_dec_float.hpp>)
        #include <boost/multiprecision/cpp_int.hpp>
        #include <boost/random.hpp>
        #include <boost/multiprecision/cpp_dec_float.hpp>
        using namespace boost::multiprecision;
using namespace boost::random;
#define BOOST_DEFINED 1
#endif
#endif
#ifndef BOOST_DEFINED
    #define BOOST_DEFINED 0
#endif

int compute_disorder(const int* perm, unsigned int len);
void print_perm(const int* perm, unsigned int n);
unsigned int min_disorder(unsigned int n);
unsigned int max_disorder(unsigned int n);

// IntT is an integral type which can change size depending on the needs of the program to optimize performance
template <typename IntT>
class PermutationHandler {
    public:
    // For parallelization
    struct ThreadReturnData {
        IntT count;
        IntT total_disorder;
        std::unordered_map<int, IntT> disorder_map;
        //int* max_permutation;
        //int* mode_permutation;
    };

    struct ThreadArgument {
        int* current_perm;
        unsigned int n;
        IntT max;
    };

    // Allows the definition of an upper bound for multithreading purposes (each call can do a chunk of the symmetric group)
    std::generator<int*> generate_permutations(int* elements, const unsigned int len, IntT max) {
        IntT iterations = 0;
        do {
            ++iterations;
            co_yield elements;
        } while (std::next_permutation(elements, elements + len) && iterations < max);
    }

    ThreadReturnData generate_permutations_threaded(const ThreadArgument &args){
        IntT count = 0;
        IntT total_disorder = 0;
        std::unordered_map<int, IntT> disorder_map;
        // Initialize the map with zeroes to avoid having to check if each entry is initialized on each loop iteration
        for (int i = static_cast<int>(min_disorder(args.n)); i <= max_disorder(args.n); ++i) {
            disorder_map[i] = 0;
        }
        for (const auto& p : generate_permutations(args.current_perm, args.n, args.max)) {
            int disorder = compute_disorder(args.current_perm, args.n);
            ++count;
            total_disorder += disorder;
            disorder_map[disorder] += 1;
        }
        delete[] args.current_perm;
        return ThreadReturnData(count, total_disorder, disorder_map);
    }

    IntT factorial(const unsigned int n){
        IntT result = 1;
        for (int i = 2; i <= n; i++) {
            result *= i;
        }
        return result;
    }

    // Converts a base-10 positive integer to the factorial number system so it can be mapped to a permutation of [n]
    int* b10_to_factoradic(IntT b10, unsigned int n){
        if (n < 1){
            throw std::invalid_argument("n must be a positive integer!");
        }
        if (b10 > factorial(n) - 1) {
            throw std::invalid_argument("b10 must be in [0, n!-1]");
        }
        // Create pointer to array of ints initialized to 0
        int* digits = new int[n]();
        // In the factorial number system, each digit has a base one higher than the previous, so radix increases
        int radix = 1;
        while (b10 != 0) {
            digits[n - radix] = static_cast<int>(b10 % radix);
            b10 /= radix;
            radix++;
        }
        return digits;
    }

    // Interpret the digits of a factoradic integer as a Lehmer code to map it to a permutation of [n]
    int* factoradic_to_perm(const int* factoradic, unsigned int n){
        int* remaining_digits = new int[n];
        for (int i = 0; i < n; i++) {
            remaining_digits[i] = i + 1;
        }
        int* permutation = new int[n];
        for (int i = 0; i < n; i++) {
            permutation[i] = remaining_digits[factoradic[i]];
            // Shift everything back by 1 to remove used digit. remaining_digits gets shorter by 1 with each iteration
            for (int j = factoradic[i]; j < n - i - 1; j++) {
                remaining_digits[j] = remaining_digits[j + 1];
            }
        }
        delete[] remaining_digits;
        return permutation;
    }

    int* b10_to_perm(IntT b10, const unsigned int n){
        int* factoradic = b10_to_factoradic(b10, n);
        int* perm = factoradic_to_perm(factoradic, n);
        delete[] factoradic;
        return perm;
    }

    IntT* partition_symmetric_group(const unsigned int n, unsigned int num_partitions){
        IntT fact_n = factorial(n);
        if (fact_n < num_partitions) {
            throw std::invalid_argument("Cannot partition a symmetric group into more than n! parts.");
        }
        auto* partitions = new IntT[num_partitions + 1]();
        for (int i = 1; i < num_partitions + 1; i++) {
            IntT upper_bound = i * (fact_n / num_partitions);
            // If the upper bound would exclude something on the high end, extend it to ensure the full space is covered
            if (i == num_partitions) {
                upper_bound = fact_n;
            }
            partitions[i] = upper_bound;
        }
        return partitions;
    }
};

#endif //PERMUTATIONS_DISORDER_FUNCTIONS_H
