"""Task: Write a Python function to find the k-th smallest element in a list.
Sample input: [7, 10, 4, 3, 20, 15], k = 3
Output: 7"""

ls=[7,10,4,3,20,15]
k=3
ls.sort()

print("Output:",ls[k-1])