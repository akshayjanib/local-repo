# 7. Identify the Least Frequent Character in a String

# Input:
# "statistics"

# Expected Output:
# Least frequent character: 'a'

string = "statistics"

min_char = min(set(string), key=string.count)

print("Least frequent character:", min_char)