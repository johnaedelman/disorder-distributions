"""
Forbidden Patterns
Let s be sigma - i.e. an unknown permutation
Keep in mind that this notation is not zero-indexed

P1 "Extreme Endpoints"
Satisfied if there exists a j in [n - 1] that satisfies one or more of the following:
1. s(1) < s(j) < s(j + 1)
2. s(1) > s(j) > s(j + 1)
3. s(j) < s(j + 1) < s(n)
4. s(j) > s(j + 1) > s(n)

P2 "Two Separated Pairs"
Satisfied if there exists an i and j in [n - 1] and a k in [2, n - 2] that satisfies all of the following:
1. s(i), s(i + 1) <= k
2. s(j), s(j + 1) > k

P3: "Three in a Row"
Satisfied if there exists a j in [n - 2] that satisfies one of the following:
1. s(j) < s(j + 1) < s(j + 2)
2. s(j) > s(j + 1) > s(j + 2)
"""

from permutation_functions import *
import itertools
import matplotlib.pyplot as pyplot


def eliminate_forbidden_patterns(perm: tuple) -> tuple:
    pyplot.show()
    print(f"\n{perm}")
    print(disorder(perm))
    pyplot.plot(tuple(range(1, len(perm) + 1)), perm, '-o', markersize=5)
    pyplot.xticks(range(1, len(perm) + 1))
    pyplot.yticks(range(1, len(perm) + 1))
    pyplot.grid(linestyle=":")
    max_disorder = get_max_disorder(perm)
    if disorder(perm) == max_disorder:
        pyplot.title(f"Disorder = {str(disorder(perm))} (maximal)")
        pyplot.show()
        return perm
    else:
        pyplot.title(f"Disorder = {str(disorder(perm))}")


    # Detect P1
    for i in range(len(perm) - 1):
        if perm[0] < perm[i] < perm[i + 1]:
            print(f"{i}: P1.1")
            pyplot.title(f"Disorder = {str(disorder(perm))}, has Extreme Endpoints")
            return eliminate_forbidden_patterns(reverse_chunk(perm, 0, i))
        if perm[0] > perm[i] > perm[i + 1]:
            print(f"{i}: P1.2")
            pyplot.title(f"Disorder = {str(disorder(perm))}, has Extreme Endpoints")
            return eliminate_forbidden_patterns(reverse_chunk(perm, 0, i))
        if perm[i] < perm[i + 1] < perm[len(perm) - 1]:
            print(f"{i}: P1.3")
            pyplot.title(f"Disorder = {str(disorder(perm))}, has Extreme Endpoints")
            return eliminate_forbidden_patterns(reverse_chunk(perm, i + 1, len(perm) - 1))
        if perm[i] > perm[i + 1] > perm[len(perm) - 1]:
            print(f"{i}: P1.4")
            pyplot.title(f"Disorder = {str(disorder(perm))}, has Extreme Endpoints")
            return eliminate_forbidden_patterns(reverse_chunk(perm, i + 1, len(perm) - 1))

    # Detect P2
    for i in range(len(perm) - 1):
        for j in range(len(perm) - 1):
            if j == i or j == i + 1 or j + 1 == i or j + 1 == i + 1:
                continue
            k = max(perm[i], perm[i + 1])
            if perm[j] > k and perm[j + 1] > k:
                print(f"i={i}, j={j}: P2")
                pyplot.title(f"Disorder = {str(disorder(perm))}, has Two Separated Pairs")
                return eliminate_forbidden_patterns(reverse_chunk(perm, min(j, i) + 1, max(j, i)))

    # Detect P3
    for i in range(len(perm) - 2):
        if perm[i] > perm[i + 1] > perm[i + 2]:
            print(f"{i}: P3.1")
            pyplot.title(f"Disorder = {str(disorder(perm))}, has Three in a Row")
            return eliminate_forbidden_patterns(swap_to_beginning(perm, i+1))
        if perm[i] < perm[i + 1] < perm[i + 2]:
            print(f"{i}: P3.2")
            pyplot.title(f"Disorder = {str(disorder(perm))}, has Three in a Row")
            return eliminate_forbidden_patterns(swap_to_beginning(perm, i+1))
    raise ValueError("No forbidden pattern found and the permutation is not maximally disordered.")

# Eliminate forbidden patterns for every permutation in Sym(n)

"""
for permutation in itertools.permutations(tuple(range(1, 7))):
    print("\n---\n")
    eliminate_forbidden_patterns(permutation)
"""

test_perm = (1, 2, 3, 4, 5, 6, 7)
eliminate_forbidden_patterns(test_perm)
