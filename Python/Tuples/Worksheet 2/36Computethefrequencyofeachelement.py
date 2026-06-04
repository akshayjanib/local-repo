# 36. Description: Compute the frequency of each element
# in a tuple and return the result as a dictionary.

# Input:
# t = (1, 2, 2, 3, 3, 3)

# Output:
# {1: 1, 2: 2, 3: 3}

t = (1, 2, 2, 3, 3, 3)

freq = {}

for item in t:

    if item in freq:
        freq[item] += 1

    else:
        freq[item] = 1

print(freq)

