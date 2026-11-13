while True:
    slime = [int(x) for x in input().split(" ")]
    print(slime)
    isMaxHeap = True
    for i in range(len(slime)):
        if ((i*2) + 1) < len(slime):
            if slime[i * 2 + 1] > slime[i]:
                isMaxHeap = False
        if ((i * 2) + 2) < len(slime):
            if slime[i * 2 + 2] > slime[i]:
                isMaxHeap = False
    print(isMaxHeap)

"""
import math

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