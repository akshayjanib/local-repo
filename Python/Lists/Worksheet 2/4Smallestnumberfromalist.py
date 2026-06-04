"""Task: Write a Python program to get the smallest number from a list.
Sample input: [1, 2, 3, 4, 5]
Output: 1"""

ls=[1,2,3,4,0]
smallest=ls[0]
for i in ls:
    if i<smallest:
        smallest=i
print(smallest)        