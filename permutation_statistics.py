import matplotlib.pyplot as plot
import subprocess
import os
import time

working_directory = os.getcwd()
exe_path = working_directory + "\\permutations\\permutations.exe"
print(working_directory)
print(exe_path)
print("WARNING: This algorithm runs in O(n*n!) time. As a consequence, it will take an obscenely long time to run for any value of n greater than around 12.")
n = int(input("Choose a nonnegative integer value for n: "))
exe_output = subprocess.run([exe_path, str(n)], capture_output=True, text=True)

print(exe_output.stderr)
permutation_data = exe_output.stdout
print(permutation_data)

permutation_data = permutation_data.split("\n")
permutation_data = permutation_data[1:]

disorder_frequency = {}
for pair in permutation_data[0].split(", "):
    k, v = pair.split(": ")
    k = int(k)
    v = int(v)
    disorder_frequency[k] = v


inverse_disorder_frequency = {v: k for k, v in disorder_frequency.items()}
# Get disorder keys and values in order (and corresponding by index)
disorder_keys = list(disorder_frequency.keys())
disorder_keys.sort()
disorder_values = [disorder_frequency[k] for k in disorder_keys]

num_permutations = int(permutation_data[1].strip("Num. permutations: "))
total_disorder = int(permutation_data[2].strip("Total disorder: "))
print(f"Mean disorder: {total_disorder / num_permutations}")
print(f"Mode disorder: {inverse_disorder_frequency[max(disorder_values)]}")


disorder_polynomial = ""
for key in disorder_keys:
    disorder_polynomial += f"{disorder_frequency[key]}q^{key} + "
disorder_polynomial = disorder_polynomial.strip("+ ")
print(disorder_polynomial)


#colors = ["#FFAEC9" if i % 2 == 1 else "#FFF301" for i in range(len(disorder_keys))]
if len(disorder_keys) % 2 == 0:
    colors = ["#000000" if i % 2 == 0 else "#FF8810" for i in range(len(disorder_keys))]
else:
    colors = ["#000000" if i % 2 == 1 else "#FF8810" for i in range(len(disorder_keys))]
bars = plot.bar(disorder_keys, disorder_values, color=colors)
plot.grid(axis="y", alpha=0.6, linestyle=":")
plot.xlabel("Disorder")
plot.ylabel("Num. Permutations")
plot.title(f"Distribution of Permutation Disorder for n={n}")
#plot.bar_label(bars, padding=-10)
plot.show()

