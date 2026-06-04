"""Task: Write a Python program to remove duplicates from a list.
Sample input: [1, 2, 3, 2, 4, 3, 5]
Output: [1, 2, 3, 4, 5]"""

list=[1,2,3,2,4,3,5]
result=[]

for i in list:
    if i not in result:
        result.append(i)
        
print("Output:",result)
