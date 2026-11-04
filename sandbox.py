import math

slime = "111: 14515200, 110: 27993600, 109: 80870400, 108: 106790400, 107: 252979200, 106: 342144000, 105: 645235200, 104: 783792000, 103: 1357344000, 102: 1592208000, 101: 2502604800, 100: 2805091200, 99: 4248864000, 98: 4619548800, 97: 6671692800, 96: 7039180800, 95: 9845982720, 94: 10181242368, 93: 13786195968, 92: 13899790080, 91: 18397472256, 90: 18207230976, 89: 23493846528, 88: 22797474048, 87: 28864184832, 86: 27536974848, 85: 34176787200, 84: 32046921216, 83: 39097444608, 82: 36108263808, 81: 43282840896, 80: 39342452472, 79: 46440810576, 78: 41608083816, 77: 48330846720, 76: 42667949880, 75: 48838494096, 74: 42522487128, 73: 47939441472, 42: 594673944, 41: 490846232, 40: 323603278, 39: 257565084, 38: 165398182, 37: 126166528, 36: 78672288, 35: 57123152, 34: 34462144, 33: 23563576, 32: 13695638, 31: 8706668, 30: 4855750, 29: 2808464, 28: 1497768, 27: 770128, 14: 2, 15: 4, 16: 34, 17: 72, 18: 344, 19: 736, 20: 2600, 21: 5504, 22: 16050, 23: 33268, 24: 84730, 25: 170952, 26: 393456, 43: 880742016, 44: 1033020656, 45: 1497024752, 46: 1706329440, 47: 2423351680, 48: 2690982944, 49: 3750522592, 50: 4068041312, 51: 5569145536, 52: 5910450304, 53: 7956339712, 54: 8277650368, 55: 10963992640, 56: 11192240736, 57: 14597917120, 58: 14641744544, 59: 18811873632, 60: 18548764064, 61: 23490375840, 62: 22792966984, 63: 28454074320, 64: 27174525048, 65: 33455130624, 66: 31474961928, 67: 38209847760, 68: 35406110664, 69: 42399714528, 70: 38726043408, 71: 45730063008, 72: 41151230352"
slime = slime.split(", ")
keys = []
values = []
lookup = {}
for s in slime:
    divided = s.split(": ")
    key = int(divided[0])
    val = int(divided[1])
    keys.append(key)
    values.append(val)
    lookup[key] = val
keys.sort()

for k in keys:
    print(f"{lookup[k]}q^{k} + ", end="")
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

"""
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