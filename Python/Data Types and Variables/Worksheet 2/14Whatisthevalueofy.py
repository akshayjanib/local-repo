# 14. Given the code:
# x = [1, 2, 3]
# y = x
# x = [4, 5, 6]
# print(y)
# What is the value of y and why?

x = [1, 2, 3]
y = x
x = [4, 5, 6]

print(y)

# y stores reference to old list [1, 2, 3]
# Reassigning x creates a new list