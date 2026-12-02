#include "disorder_functions.h"

int compute_disorder(const int* perm, const unsigned int len) {
    int disorder = 0;
    for (size_t i = 1; i < len; i++) {
        disorder += abs(perm[i] - perm[i - 1]);
    }
    return disorder;
}

void print_perm(const int* perm, const unsigned int n) {
    for (int i = 0; i < n; i++) {
        std::cout << perm[i] << " ";
    }
    std::cout << std::endl;
}

unsigned int min_disorder(const unsigned int n) {
    return n - 1;
}

unsigned int max_disorder(const unsigned int n){
    return (n*n)/2 - 1; // Integer division behaves as floor function for positive integers
}
