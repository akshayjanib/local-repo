# 14. Toggle a Specific Bit in an Integer
# Given a number and a bit position, write an expression to toggle (flip) that bit.

n = 12
bit_position = 2

print(n ^ (1 << bit_position))