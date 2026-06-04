# 48. Filter Strings with a Combination of k Substrings

# Input:
# lst = ["applebanana", "apple", "banana", "applebananacherry"]
# substrings = ["apple", "banana"]

# Expected Output:
# ['applebanana', 'applebananacherry']

lst = ["applebanana", "apple", "banana", "applebananacherry"]

substrings = ["apple", "banana"]

result = []

for item in lst:
    if all(sub in item for sub in substrings):
        result.append(item)

print(result)