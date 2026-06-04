"""Task: Write a Python program to get the largest number from a list.
Sample input: [1, 2, 3, 4, 5]
Output: 5"""
s = [1, 2, 3, 4, 5]

largest = s[0]

for i in s:
    if i > largest:
        largest = i

print(largest)

#print(max(s))
