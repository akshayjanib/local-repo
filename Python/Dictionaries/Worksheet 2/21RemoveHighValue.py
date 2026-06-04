"""21. Remove High-Value Keys
Remove all keys whose value is greater than a given number. Ignore non-numeric values.
Input: d = {'a': 5, 'b': 10, 'c': 15, 'd': 'big'}, limit = 10
Expected Output: {'a': 5, 'b': 10, 'd': 'big'}"""

d = {'a': 5, 'b': 10, 'c': 15, 'd': 'big'}
limit = 10

result = {}

for k, v in d.items():
    if isinstance(v, (int, float)):
        if v <= limit:
            result[k] = v
    else:
        result[k] = v

print(result)