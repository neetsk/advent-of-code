# 2026 Day 2 - Fulminating Farmland

color_dict = {
    "r" : 1,
    "o" : 2,
    "y" : 3,
    "g" : 4,
    "b" : 5,
    "v" : 6,
}

file = open("C:/Users/minij/Desktop/Adventofcode/2026/day2input.txt")

str = file.read()

dist = 0
prev = str[0]

for i in range(len(str)):
    if i == 0:
        if str[i] == 'r':
            dist = len(color_dict)
        else:
            dist = color_dict[str[i]] - 1
    elif color_dict[str[i]] > color_dict[prev]:
        dist += (color_dict[str[i]] - color_dict[prev])
    elif color_dict[str[i]] < color_dict[prev]:
        dist += (len(color_dict) - (color_dict[prev] - color_dict[str[i]]))
    else:
        dist += len(color_dict)
    prev = str[i]

print(dist)
        
    
