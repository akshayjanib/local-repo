"""16. Log Session Nested Dictionary from List
Given a list, build a nested dictionary where each item is a deeper level (like a Russian doll).
Input: lst = ['a', 'b', 'c', 'd']
Expected Output: {'a': {'b': {'c': {'d': {}}}}}"""

lst = ['a', 'b', 'c', 'd']

result = {}
current = result

for item in lst:
    current[item] = {}
    current = current[item]

print(result)