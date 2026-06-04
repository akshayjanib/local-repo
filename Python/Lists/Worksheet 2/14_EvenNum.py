"""Task: Write a Python program to create a list of even numbers from a given list using list comprehension.
Sample input: [1, 2, 3, 4, 5, 6, 7, 8, 9, 10]
Output: [2, 4, 6, 8, 10]"""

ls1=[1,2,3,4,5,6,7,8,9,10]
ls2=[]

for i in ls1:
    if i%2==0:
        ls2.append(i)

print(ls2)        