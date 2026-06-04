# 4. Given x = [1, 2, 3] and y = x, then x[0] = 9.
# What are the values of x and y? Explain the behavior.

x = [1, 2, 3]

# y points to same list as x
y = x

# Change first element of x
x[0] = 9

# Both variables change because both refer to same list
print(x)
print(y)