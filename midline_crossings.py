import matplotlib.pyplot as pyplot
from permutation_functions import *

test_perm = (1, 2, 3, 4, 5, 6, 7)
n = len(test_perm)
midline = (n + 1) / 2

while True:
    pyplot.xticks(range(1, n + 1))
    pyplot.yticks(range(1, n + 1))
    pyplot.grid(linestyle=":")
    pyplot.axline((1, (n + 1) / 2), (2, (n + 1) / 2))
    pyplot.plot(tuple(range(1,n + 1)), test_perm, '-o', markersize=5)

    k = 0
    for i in range(n - 1):
        # TODO: Make sure this is mathematically sound
        if (test_perm[i] > midline >= test_perm[i + 1]) or (test_perm[i] < midline <= test_perm[i + 1]):
            k += 1

    pyplot.title(f"Disorder = {str(disorder(test_perm))}, k = {str(k)}")
    pyplot.show()

    swaps = [int(x) for x in input("Indices to swap: ").split(" ")]
    test_perm = swap(test_perm, swaps[0] - 1, swaps[1] - 1)

