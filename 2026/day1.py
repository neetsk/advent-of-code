# 2026 Day 1 - Dusty Shed

id_dict = {}

file = open("C:/Users/minij/Desktop/Adventofcode/2026/day1input1.txt")

with file as f:
    for x in f:
        x = x.strip()
        if x in id_dict:
            id_dict[x] = id_dict[x] + 1
        else:
            id_dict[x] = 1

freq_list = list(id_dict.items())
sort_freq_list = []
num_mult = len(freq_list)

for i in range(num_mult):
    highest = 0
    highest_key = 0
    for x in range(len(freq_list)):
        if freq_list[x][1] > highest:
            highest = freq_list[x][1]
            highest_key = freq_list[x][0]

    sort_freq_list.append((highest_key, highest))
    freq_list.remove((highest_key, highest))

answer = 1

for i in range(3):
    answer = answer * int(sort_freq_list[i][0])

print("Highest 3 Freq: " + str(answer))
answer = 1

for i in range(num_mult - 3, num_mult):
    answer = answer * int(sort_freq_list[i][0])

print("Lowest 3 Freq: " + str(answer))

file.close()
