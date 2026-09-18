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

test_permutation = (5, 4, 3, 2, 1)
for i in range(len(test_permutation) - 1):
    if test_permutation[0] < test_permutation[i] < test_permutation[i + 1]:
        print(f"{i}: P1.1")
    if test_permutation[0] > test_permutation[i] > test_permutation[i + 1]:
        print(f"{i}: P1.2")
    if test_permutation[i] < test_permutation[i + 1] < test_permutation[len(test_permutation) - 1]:
        print(f"{i}: P1.3")
    if test_permutation[i] > test_permutation[i + 1] > test_permutation[len(test_permutation) - 1]:
        print(f"{i}: P1.4")

for i in range(len(test_permutation) - 1):
    

