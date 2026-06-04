# 30. Count Frequency of Words in String (Short Form)

# Input:
# "apple apple orange"

# Expected Output:
# {'apple': 2, 'orange': 1}

string = "apple apple orange"

words = string.split()

result = {}

for word in words:
    result[word] = result.get(word, 0) + 1

print(result)