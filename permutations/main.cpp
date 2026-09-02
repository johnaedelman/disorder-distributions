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

        static int compute_disorder(int* perm, const unsigned int len) {
            int disorder = 0;
            for (size_t i = 1; i < len; i++) {
                disorder += abs(perm[i] - perm[i - 1]);
            }
            return disorder;
        }
};

int main(int argc, char* argv[]) {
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