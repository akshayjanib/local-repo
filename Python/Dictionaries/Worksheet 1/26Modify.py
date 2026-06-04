# 26. Show what happens when you do b = a
# and then modify b['x']

# Sample Input:
# a = {'x': [1, 2]}

a = {'x': [1, 2]}

b = a

b['x'].append(3)

print("a =", a)
print("b =", b)