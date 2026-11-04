#include <iostream>
#include <unordered_map>
#include <algorithm>
#include <generator>
#include <chrono>
#include <format>
#include <thread>
#include <future>


// For parallelization
struct ThreadReturnData {
    unsigned long long count;
    unsigned long long total_disorder;
    //int* max_permutation;
    //int* mode_permutation;
};

struct ThreadArgument {
    int* current_perm;
    unsigned int n;
    unsigned long long max;
};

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

    static ThreadReturnData generate_permutations_threaded(const ThreadArgument &args){
        unsigned long long count = 0;
        unsigned long long total_disorder = 0;
        for (const auto& p : generate_permutations(args.current_perm, args.n, args.max)) {
            int disorder = compute_disorder(args.current_perm, args.n);
            count++;
            total_disorder += disorder;
        }
        delete[] args.current_perm;
        return ThreadReturnData(count, total_disorder);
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

    static unsigned long long* partition_symmetric_group(const unsigned int n, const unsigned int num_partitions) {
        unsigned long long fact_n = factorial(n);
        if (fact_n < num_partitions) {
            throw std::invalid_argument("Cannot partition a symmetric group into more than n! subgroups.");
        }
        auto* partitions = new unsigned long long[num_partitions + 1]();
        for (int i = 1; i < num_partitions + 1; i++) {
            unsigned long long upper_bound = i * (fact_n / num_partitions);
            // If the upper bound would exclude something on the high end, extend it to ensure the full space is covered
            if (i == num_partitions) {
                upper_bound = fact_n;
            }
            partitions[i] = upper_bound;
        }
        return partitions;
    }

    static void print_perm(const int* perm, const unsigned int n) {
        for (int i = 0; i < n; i++) {
            std::cout << perm[i] << " ";
        }
        std::cout << std::endl;
    }
};


int main(int argc, char* argv[]) {
    int n = 12;
    unsigned int num_threads = std::thread::hardware_concurrency();
    std::cout << "Spinning up " << num_threads << " threads..." << std::endl;

    unsigned long long* partitioned = PermutationHandler::partition_symmetric_group(n, num_threads);

    std::vector<std::future<ThreadReturnData>> threads;
    threads.reserve(num_threads);


    const auto start = std::chrono::system_clock::now();
    for (int i = 0; i < num_threads; i++) {
        int* current_perm = PermutationHandler::b10_to_perm(partitioned[i], n);
        threads.push_back(std::async(std::launch::async, PermutationHandler::generate_permutations_threaded, ThreadArgument(current_perm, n, partitioned[i+1]-partitioned[i])));
    }

    std::vector<ThreadReturnData> data_dump;
    data_dump.reserve(num_threads);
    for (auto &t : threads) {
        data_dump.push_back(t.get());
    }
    unsigned long long count = 0;
    unsigned long long total_disorder = 0;
    for (ThreadReturnData tdata : data_dump) {
        count += tdata.count;
        total_disorder += tdata.total_disorder;
    }

    std::cout << "Num. permutations: " << count << std::endl;
    std::cout << "Total disorder: " << total_disorder << std::endl;


    delete[] partitioned;
    const auto end = std::chrono::system_clock::now();
    const std::chrono::duration<double> elapsed_seconds = end-start;
    std::cout << "Completed in " << elapsed_seconds << std::endl;

    /*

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
    */
    return 0;
}