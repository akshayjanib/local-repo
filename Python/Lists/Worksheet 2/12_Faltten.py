"""Task: Write a Python program to flatten a shallow list.
Sample input: [[1, 2], [3, 4], [5, 6]]
Output: [1, 2, 3, 4, 5, 6]"""

ls=[[1,2],[3,4],[5,6]]
result=[]
for sublist in ls:
    for item in sublist:
        result.append(item)
        
print("Output:",result)