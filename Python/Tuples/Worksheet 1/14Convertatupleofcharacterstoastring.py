# 14. Description: Convert a tuple of characters to a string
# and then back to a tuple.

# Input:
# t = ('P', 'y', 't', 'h', 'o', 'n')

# Output:
# String: "Python"
# Tuple: ('P', 'y', 't', 'h', 'o', 'n')

t = ('P', 'y', 't', 'h', 'o', 'n')

text = ''.join(t)

print("String:", text)

new_tuple = tuple(text)

print("Tuple:", new_tuple)
