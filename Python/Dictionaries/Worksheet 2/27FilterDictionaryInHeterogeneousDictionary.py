"""27. Filter Dictionary Values in Heterogeneous Dictionary
Your dictionary has mixed value types. Filter only the integer values into a new dictionary.
Input: d = {'x': 100, 'y': 'hello', 'z': 200}
Expected Output: {'x': 100, 'z': 200}"""

d = {'x': 100, 'y': 'hello', 'z': 200}

result = {}

for k, v in d.items():
    if isinstance(v, int):
        result[k] = v

print(result)