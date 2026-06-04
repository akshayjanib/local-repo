# 40. Description: Perform elementwise AND and XOR operations
# between two tuples of integers of equal length.

# Input:
# t1 = (1, 2, 3)
# t2 = (2, 2, 2)

# Output:
# AND: (0, 2, 2)
# XOR: (3, 0, 1)

t1 = (1, 2, 3)
t2 = (2, 2, 2)

and_result = tuple(t1[i] & t2[i] for i in range(len(t1)))
xor_result = tuple(t1[i] ^ t2[i] for i in range(len(t1)))

print("AND:", and_result)
print("XOR:", xor_result)
