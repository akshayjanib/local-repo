"""Task: Write a Python program to find the common elements between two lists.
Sample input: [1, 2, 3, 4], [3, 4, 5, 6]
Output: [3, 4]"""

ls1=[1,2,3,4]
ls2=[3,4,5,6]
result=[]
for i in ls1:
    for j in ls2:
        if i==j:
            result.append(i)
            
print(result)            