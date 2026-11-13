#include <iostream>
#include <unordered_map>
#include <algorithm>
#include <generator>
#include <chrono>
#include <filesystem>
#include <format>
#include <thread>
#include <future>


// For parallelization
struct ThreadReturnData {
    unsigned long long count;
    unsigned long long total_disorder;
    std::unordered_map<int, unsigned long long> disorder_map;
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
        std::unordered_map<int, unsigned long long> disorder_map;
        // Initialize the map with zeroes to avoid having to check if each entry is initialized on each loop iteration
        for (int i = static_cast<int>(min_disorder(args.n)); i < max_disorder(args.n); i++) {
            disorder_map[i] = 0;
        }
        for (const auto& p : generate_permutations(args.current_perm, args.n, args.max)) {
            int disorder = compute_disorder(args.current_perm, args.n);
            count++;
            total_disorder += disorder;
            disorder_map[disorder] += 1;
        }
        delete[] args.current_perm;
        return ThreadReturnData(count, total_disorder, disorder_map);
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
            throw std::invalid_argument("Cannot partition a symmetric group into more than n! parts.");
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

    static unsigned int min_disorder(const unsigned int n) {
        return n - 1;
    }

    static unsigned int max_disorder(const unsigned int n){
        return (n*n)/2 - 1; // Integer division behaves as floor function for positive integers
    }
};


int main(int argc, char* argv[]) {

    if (argc != 2 && argc != 3) {
        throw std::invalid_argument("Received improper number of arguments!");
    }

    // Defaults to number of logical processors available to the system
    unsigned int num_threads = std::thread::hardware_concurrency();
    const unsigned int n = std::stoi(argv[1]);
    if (n < 2) {
        throw std::invalid_argument("n must be >= 2");
    }
    if (argc == 3) {
        num_threads = std::stoi(argv[2]);
    }
    // Ensures that the partitioning doesn't break things for low values of n
    if (num_threads > PermutationHandler::factorial(n)) {
        num_threads = n;
    }

    std::cout << "Spinning up " << num_threads << " threads..." << std::endl;

    unsigned long long* partitioned = PermutationHandler::partition_symmetric_group(n, num_threads);
    std::vector<std::future<ThreadReturnData>> threads;
    threads.reserve(num_threads);
    const auto start = std::chrono::system_clock::now();

    // Creates the threads, each of which will execute on one part of the partitioned symmetric group
    for (int i = 0; i < num_threads; i++) {
        int* current_perm = PermutationHandler::b10_to_perm(partitioned[i], n);
        threads.push_back(std::async(std::launch::async, PermutationHandler::generate_permutations_threaded, ThreadArgument(current_perm, n, partitioned[i+1]-partitioned[i])));
    }
    delete[] partitioned;

    std::vector<ThreadReturnData> data_dump;
    data_dump.reserve(num_threads);
    for (auto &t : threads) {
        data_dump.push_back(t.get());
    }
    unsigned long long count = 0;
    unsigned long long total_disorder = 0;
    std::unordered_map<int, unsigned long long> disorder_map;

    // Extract data from individual thread data dumps
    for (ThreadReturnData tdata : data_dump) {
        count += tdata.count;
        total_disorder += tdata.total_disorder;
        for (const auto& [key, value] : tdata.disorder_map) {
            if (disorder_map.contains(key)) {
                disorder_map[key] += value;
            } else {
                disorder_map[key] = value;
            }
        }
    }

    // Print data
    int iterations = 0;
    for (const auto& [key, value] : disorder_map) {
        std::cout << key << ": " << value;
        if (iterations < static_cast<long long>(disorder_map.size()) - 1) {
            std::cout << ", ";
        }
        iterations++;
    }
    std::cout << std::endl;
    std::cout << "Num. permutations: " << count << std::endl;
    std::cout << "Total disorder: " << total_disorder << std::endl;

    const auto end = std::chrono::system_clock::now();
    const std::chrono::duration<double> elapsed_seconds = end-start;
    std::cout << "Completed in " << elapsed_seconds << std::endl;
    return 0;
}