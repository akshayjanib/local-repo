# 20. Remove key 'z' from d only if it exists

# Sample Input:
# d = {'x': 1, 'y': 2}

# Expected Output:
# Key not found

d = {'x': 1, 'y': 2}

if 'z' in d:
    del d['z']
else:
    print('Key not found')