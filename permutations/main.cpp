#include <iostream>
#include <unordered_map>
#include <algorithm>
#include <generator>
#include <chrono>
#include <format>

class PermutationHandler {
public:
        static std::generator<int*> generate_permutations(int* elements, const unsigned int len) {
            do {
                co_yield elements;
            } while (std::next_permutation(elements, elements + len));
        }

        // Allows the definition of an upper bound for multithreading purposes
        static std::generator<int*> generate_permutations(int* elements, const unsigned int len, unsigned long long max) {
            unsigned long long iterations = 0;
            do {
                iterations++;
                co_yield elements;
            } while (std::next_permutation(elements, elements + len) && iterations < max);
        }

        static int compute_disorder(const int* perm, const unsigned int len) {
            int disorder = 0;
            for (size_t i = 1; i < len; i++) {
                disorder += abs(perm[i] - perm[i - 1]);
            }
            return disorder;
        }

        static unsigned long long factorial(const unsigned int n) {
            unsigned long long result = 1;
            for (int i = 2; i <= n; i++) {
                result *= i;
            }
            return result;
        }

        // Converts a base-10 positive integer to the factorial number system so it can be mapped to a permutation of [n]
        static int* b10_to_factoradic(unsigned long long b10, const unsigned int n) {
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
        static int* factoradic_to_perm(const int* factoradic, const unsigned int n) {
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

        static int* b10_to_perm(unsigned long long b10, const unsigned int n) {
                int* factoradic = b10_to_factoradic(b10, n);
                int* perm = factoradic_to_perm(factoradic, n);
                delete[] factoradic;
                return perm;
            }
};

int main(int argc, char* argv[]) {
    /*
    int n = 5;
    int* test1 = PermutationHandler::b10_to_perm(0, n);
    int* test2 = PermutationHandler::b10_to_perm(119, n);
    for (int i = 0; i < n; i++) {
        std::cout << test2[i] << ", ";
    }
    std::cout << std::endl;
    for (int i = 0; i < n; i++) {
        std::cout << test1[i] << ":";
    }
    std::cout << std::endl;
    for (const auto& p : PermutationHandler::generate_permutations(test1, n, 20)) {
        for (int i = 0; i < n; i++) {
            std::cout << p[i] << ", ";
        }
        std::cout << std::endl;
    }
    std::cout << std::endl;
    for (const auto& p : PermutationHandler::generate_permutations(test2, n, 10)) {
        for (int i = 0; i < n; i++) {
            std::cout << p[i] << ", ";
        }
        std::cout << std::endl;
    }

    delete[] test1;
    delete[] test2;
    */

    if (argc != 2) {
        throw std::invalid_argument("Received improper number of arguments!");
    }
    const unsigned int n = std::stoi(argv[1]);
    int* data = new int[n];
    for (int i = 0; i < n; i++) {
        data[i] = i + 1;
    }
    std::unordered_map<int, unsigned long long> permutations;
    unsigned long long count = 0;
    unsigned long long total_disorder = 0;
    int max_disorder = 0;
    int* max_permutation = new int[n];
    max_permutation[0] = 0;

    const auto start = std::chrono::system_clock::now();
    for (const auto& p : PermutationHandler::generate_permutations(data, n)) {
        int current_disorder = PermutationHandler::compute_disorder(p, n);
        if (permutations.contains(current_disorder)) {
            permutations[current_disorder] += 1;
        } else {
            permutations[current_disorder] = 1;
        }
        if (current_disorder > max_disorder) {
            max_disorder = current_disorder;
            std::copy_n(p, n, max_permutation);
        }
        count++;
        total_disorder += current_disorder;
    }

    int iterations = 0;
    for (const auto& [key, value] : permutations) {
        std::cout << key << ": " << value;
        if (iterations < static_cast<long long>(permutations.size()) - 1) {
            std::cout << ", ";
        }
        iterations++;
    }
    std::cout << std::endl;
    std::cout << "Num. permutations: " << count << std::endl;
    std::cout << "Total disorder: " << total_disorder << std::endl;
    std::cout << "Maximally disordered permutation: (";
    for (int i = 0; i < n; i++) {
        std::cout << max_permutation[i];
        if (i < n - 1) {
            std::cout <<", ";
        }
    }
    std::cout << "), disorder " << max_disorder << std::endl;
    // Commenting out this stuff, as the statistical analysis should be done in Python
    //std::cout << "Avg. disorder: " << total_disorder / static_cast<double>(count) << std::endl;
    //std::cout << "Max disorder: " << max_disorder << std::endl;
    const auto end = std::chrono::system_clock::now();
    const std::chrono::duration<double> elapsed_seconds = end-start;
    std::cout << "Completed in " << elapsed_seconds << std::endl;
    delete[] data;
    data = nullptr;

    return 0;
}