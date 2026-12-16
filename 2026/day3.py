# Day 3 - Foggy Forest
import math

def choice(n, k):
    if n < k:
        return 0
    if n == k:
        return 1
    num = math.factorial(n)
    denm = math.factorial(k) * math.factorial(n - k)
    return num / denm

file = open("C:/Users/minij/Desktop/Adventofcode/2026/day3input.txt")

lines = []

with file as f:
    for x in f:
        str = x.strip()
        lines.append(str)

squares = 0
rectangles = 0

for i in range(len(lines)):
    for j in range(i + 1, len(lines)):
        bitwise = 0
        k_vals = []
        for k in range(len(lines)):
            if lines[i][k] == "#" and lines[j][k] == "#":
                bitwise += 1 #finds rectangles
                k_vals.append(k) #used to find squares only
        for l in range(len(k_vals)): #find the squares
            for m in range(l + 1, len(k_vals)):
                if k_vals[m] - k_vals[l] == (j - i):
                    squares += 1
        rectangles += choice(bitwise, 2)

print(squares)


