#include "disorder_functions.h"


int main(int argc, char* argv[]) {
    PermutationHandler<uint1024_t> pHandler = PermutationHandler<uint1024_t>();
    const unsigned int sample_n = 8;
    std::vector<std::uint32_t> seed_data(mt19937::state_size);
    std::ranges::generate(seed_data, std::ref(rand));

    seed_seq seq(seed_data.begin(), seed_data.end());

    mt19937 base_gen(seq);
    independent_bits_engine<mt19937, 1024, uint1024_t> rng(base_gen);
    std::vector<int> sequence;
    for (unsigned int n = 18; n <= 18; n++) {
        std::unordered_map<int, uint1024_t> disorder_map;

        uint1024_t lower = 0;
        uint1024_t upper = 0;
        uint1024_t total_disorder = 0;
        for (int i = static_cast<int>(min_disorder(n)); i <= max_disorder(n); i++) {
            disorder_map[i] = 0;
        }
        const auto start = std::chrono::system_clock::now();
        uint1024_t factn = pHandler.factorial(n);
        uint1024_t fact = pHandler.factorial(sample_n);
        uint1024_t bound_boost = factn / fact;
        std::random_device rand;


        for (int i = 0; i < fact; i++) {
            lower = upper;
            upper = lower + bound_boost;

            uniform_int_distribution<uint1024_t> dist(lower, upper);
            uint1024_t yo = dist(rng);

            int* hi = pHandler.b10_to_perm(yo, n);
            int disorder = compute_disorder(hi, n);
            disorder_map[disorder] += 1;
            delete[] hi;
        }
        std::cout << "-----" << std::endl << "n = " << n << std::endl;
        uint1024_t max_val = 0;
        int max_n = 0;
        for (int i = static_cast<int>(min_disorder(n)); i <= max_disorder(n); i++) {
            if (disorder_map[i] > max_val) {
                max_n = i;
                max_val = disorder_map[i];
            }
            total_disorder += disorder_map[i]*i;
        }
        std::cout << total_disorder << std::endl;
        std::cout << total_disorder.convert_to<cpp_dec_float_50>() / pHandler.factorial(sample_n).convert_to<cpp_dec_float_50>() << std::endl;
        std::cout << ((n*n)-1)/3.0 << std::endl;
        const auto end = std::chrono::system_clock::now();
        const std::chrono::duration<double> elapsed_seconds = end-start;
        std::cout << "Completed in " << elapsed_seconds << std::endl;

        std::cout << std::endl << max_n << std::endl;
        sequence.push_back(max_n);
    }
    for (int i : sequence) {
        std::cout << i << ", ";
    }

    /*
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

    uint1024_t* partitioned = PermutationHandler::partition_symmetric_group(n, num_threads);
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
    uint1024_t count = 0;
    uint1024_t total_disorder = 0;
    std::unordered_map<int, uint1024_t> disorder_map;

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
    */
    return 0;
}