#Find the Largest of Three Numbers Using Only Expressions
#Without using if, elif, or any function, write an expression to find the largest of three given numbers.
#Sample Input: a = 14, b = 27, c = 19

a = 14
b = 27
c = 19

print((a > b and a > c and a) or (b > c and b) or c)