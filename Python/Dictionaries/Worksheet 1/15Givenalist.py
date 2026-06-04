# 15. Given a list ['dog', 'cat', 'rabbit'],
# create a dictionary with words as keys
# and their lengths as values

# Expected Output:
# {'dog': 3, 'cat': 3, 'rabbit': 6}

words = ['dog', 'cat', 'rabbit']

result = {}

for word in words:
    result[word] = len(word)

print(result)