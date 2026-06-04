"""Task: Write a Python program to combine two lists into a dictionary.
Sample input: ['a', 'b', 'c'], [1, 2, 3]
Output: {'a': 1, 'b': 2, 'c': 3}"""
ls1=['a','b','c']
ls2=[1,2,3]

result={}

for i in range(len(ls1)):
    result[ls1[i]]=ls2[i]
    
print("Output:",result)    