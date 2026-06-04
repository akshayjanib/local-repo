# 19. Find the Difference Between the Largest and Smallest of Three Numbers (Using Only Expressions)
# Write an expression to find the difference between the largest and the smallest of three numbers.

a = 8
b = 27
c = 14

largest = (a > b and a > c and a) or (b > c and b) or c
smallest = (a < b and a < c and a) or (b < c and b) or c

print(largest - smallest)