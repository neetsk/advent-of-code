# 2026 Day 2 - Fulminating Farmland

color_dict = {
    "r" : 1,
    "o" : 2,
    "y" : 3,
    "g" : 4,
    "b" : 5,
    "v" : 6,
}

color_freq = {
    "r" : 0,
    "o" : 0,
    "y" : 0,
    "g" : 0,
    "b" : 0,
    "v" : 0,
}

file = open("C:/Users/minij/Desktop/Adventofcode/2026/day2input.txt")

str = file.read()

for i in range(len(str)):
    color_freq[str[i]] += 1

str = ""

str = str + ("r" * color_freq["r"])
str = str + ("v" * color_freq["v"])
str = str + ("b" * color_freq["b"])
str = str + ("g" * color_freq["g"])
str = str + ("y" * color_freq["y"])
str = str + ("o" * color_freq["o"])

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
        
    
