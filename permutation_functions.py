import math

def disorder(perm: tuple) -> int:
    d = 0
    for i in range(len(perm) - 1):
        d += abs(perm[i] - perm[i+1])
    return d


def swap(t: tuple, i: int, j: int) -> tuple:
    if i < j:
        return t[0:i] + (t[j], ) + t[i+1:j] + (t[i], ) + t[j+1:len(t)]
    elif i > j:
        return t[0:j] + (t[i],) + t[j + 1:i] + (t[j],) + t[i + 1:len(t)]
    else:
        return t

def swap_to_beginning(t: tuple, i: int) -> tuple:
    return (t[i], ) + t[0:i] + t[i+1:len(t)]

def reverse_chunk(t: tuple, i: int, j:int) -> tuple:
    if j < i:
        temp = i
        i = j
        j = temp
    while i < j:
        t = swap(t, i, j)
        i += 1
        j -= 1
    return t

def get_max_disorder(p: tuple) -> int:
    return math.floor((len(p) ** 2)/2) - 1
