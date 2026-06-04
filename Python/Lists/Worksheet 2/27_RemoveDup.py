"""Task: Write a Python function to remove duplicates from a list while preserving the original order of the remaining elements.
Sample input: [1, 2, 2, 3, 4, 4, 5, 6, 5]
Output: [1, 2, 3, 4, 5, 6]"""

ls=[1,2,2,3,4,4,5,6,5]
result=[]
for i in ls:
    if i not in result:
        result.append(i)
        
print(result)        