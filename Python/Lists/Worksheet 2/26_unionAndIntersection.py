"""Task: Write a Python function to find the union and intersection of two lists.
Sample input: [1, 2, 3, 4], [3, 4, 5, 6]
Output: Union: [1, 2, 3, 4, 5, 6]
Intersection: [3, 4]"""

ls1=[1,2,3,4]
ls2=[3,4,5,6]
union=[]
for i in ls1:
    if i not in union:
        union.append(i)
for j in ls2:
    if j not in union:
        union.append(j)        
print(union)

intersection=[]        
for i in ls1:
    for j in ls2:
        if i==j:
            intersection.append(i)
print(intersection)            
            
