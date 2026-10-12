import math

test_range = 15

total = 0
for n in range(2, test_range):
    for i in range(1, n):
        total += ((n - i) * i)
    print(f"{n}: {total}")
    print(((total * 2*(n-1))*math.factorial(n-2))/math.factorial(n))

"""


val = 2
n = 40
for i in range(3, n):
    val *= (i - 1)
    print(f"n={i}: {val}")
    formula_val = 2*(i-1)*math.factorial(i-2)
    if not (formula_val == val):
        raise ValueError("Failed")
"""