"""17. Flip Nested Dictionary
Given a nested dictionary, swap the outer and inner keys. Who becomes the new outer boss?
Input: d = {'x': {'p': 1}, 'y': {'q': 2}}
Expected Output: {'p': {'x': 1}, 'q': {'y': 2}}"""


d = {'x': {'p': 1}, 'y': {'q': 2}}

result = {}

for outer_key, inner_dict in d.items():
    for inner_key, value in inner_dict.items():
        result[inner_key] = {outer_key: value}

print(result)