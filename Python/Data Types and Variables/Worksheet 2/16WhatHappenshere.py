# 16. Explain what happens here:
# x = 1000
# y = 1000
# print(x is y)
# Why might this print False?

x = 1000
y = 1000

print(x is y)

# 'is' checks memory location, not value
# Large integers may be stored in different memory locations