import math
from math import floor


def mode(n: int):
    if n < 8 or int(n) != n:
        raise Exception("n must be an integer >= 8")
    n = n - 8
    return 21 + 6*n + 2*(3*(floor((n+4)/6)**2 + floor(n/6)**2 - floor((n+4)/6) - floor(n/6)) + floor((n+4)/6)*((n+4) % 6) + floor(n/6)*(n % 6))


def mean(n: int):
    return round((n**2 - 1)/3, 3)


for i in range(8, 500):
    mu = mean(i)
    m = mode(i)
   # if abs(mu - m) > 1:
    #    print(f"{i}: {m}, {mu}")
    if mu == m:
        print(f"{i}: {m}, {mu}")
# Interesting sixfold symmetry here. Every sixth term starting at n=12, the mode is 4/3 away from the mean; specifically, it's greater
# It seems like the mode is actually greater than or equal to the mean for all values of n >= 8 (actually, > 6, but we're sticking to the world of the mode formula here)
# Another sixfold symmetry. mode=mean at 8, 14, 20, 26... and at 10, 16, 22, 28...

"""


# To factorial number system
def b10_to_factoradic(decomposable: int, n: int) -> str:
    digits = ""
    radix = 1
    if decomposable == 0:
        digits += "0:"
    while decomposable != 0:
        digits = str(decomposable % radix) + ":" + digits
        decomposable = decomposable // radix
        radix += 1
    digits = digits[:len(digits) - 1]
    while len(digits.split(":")) < n:
        digits = "0:" + digits
    return digits


# To base 10
def factoradic_to_b10(to_int: str) -> int:
    digits_to_proc = to_int.split(":")
    digits_to_proc = [int(i) for i in digits_to_proc]
    digits_to_proc.reverse()
    result = 0
    for i in range(len(digits_to_proc)):
        result += digits_to_proc[i] * math.factorial(i)
    return result


# To permutation
def factoradic_to_perm(factoradic: str) -> tuple:
    digits_to_proc = factoradic.split(":")
    digits_to_proc = [int(x) for x in digits_to_proc]
    print(digits_to_proc)
    remaining_digits = [i for i in range(len(digits_to_proc))]
    permutation = [digits_to_proc[0] + 1]
    remaining_digits.remove(digits_to_proc[0])
    print(remaining_digits)
    for i in range(1, len(digits_to_proc)):
        print(digits_to_proc[i])
        permutation.append(remaining_digits[digits_to_proc[i]] + 1)
        remaining_digits.pop(digits_to_proc[i])
    return tuple(permutation)


fact = b10_to_factoradic(6, 4)
print(fact)
num = factoradic_to_b10("2:1:0")
print(num)
perm = factoradic_to_perm(fact)

print(perm)
modes = [1, 1, 3, 5, 7, 11, 17, 21, 27, 33, 41, 49, 57, 65, 75]
for n in range(1, len(modes) + 1):
    max_disorder = math.floor((n ** 2)/2) - 1
    print(f"n: {n}, Max disorder: {max_disorder}, mode: {modes[n-1]}, ratio: {modes[n-1]/max_disorder}")

test_range = 15

total = 0
for n in range(2, test_range):
    for i in range(1, n):
        total += ((n - i) * i)
    print(f"{n}: {total}")
    print(((total * 2*(n-1))*math.factorial(n-2))/math.factorial(n))

val = 2
n = 40
for i in range(3, n):
    val *= (i - 1)
    print(f"n={i}: {val}")
    formula_val = 2*(i-1)*math.factorial(i-2)
    if not (formula_val == val):
        raise ValueError("Failed")
"""