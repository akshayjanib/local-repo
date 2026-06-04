# 13. Find the Second Largest of Three Numbers
# Write an expression (no functions, no if) to get the second largest value among three numbers.

a = 20
b = 12
c = 18

print(a + b + c - ((a > b and a > c and a) or (b > c and b) or c) - ((a < b and a < c and a) or (b < c and b) or c))