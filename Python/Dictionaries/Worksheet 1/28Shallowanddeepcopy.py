# 28. Difference between shallow copy and deep copy

import copy

data = {
    'numbers': [1, 2, 3]
}

shallow = copy.copy(data)
deep = copy.deepcopy(data)

shallow['numbers'].append(4)

print("Original:", data)
print("Shallow :", shallow)
print("Deep    :", deep)