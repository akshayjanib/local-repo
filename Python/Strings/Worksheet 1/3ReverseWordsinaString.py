# 3. Reverse Words in a String

# Input:
# "I love Python"

# Expected Output:
# "Python love I"

string = "I love Python"

words = string.split()

reversed_words = words[::-1]

result = " ".join(reversed_words)

print(result)