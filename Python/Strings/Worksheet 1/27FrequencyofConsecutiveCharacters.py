# 27. Frequency of Consecutive Characters

# Input:
# "aabccddd"

# Expected Output:
# {'a': 2, 'b': 1, 'c': 2, 'd': 3}

string = "aabccddd"

result = {}
count = 1

for i in range(1, len(string)):
    if string[i] == string[i - 1]:
        count += 1
    else:
        result[string[i - 1]] = count
        count = 1

result[string[-1]] = count

print(result)