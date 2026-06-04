"""Task: Write a Python function to reverse a list at a specific location.
Sample input: [1, 2, 3, 4, 5, 6], position: 3
Output: [1, 2, 3, 6, 5, 4]"""

def reverse_from_position(lst,pos):
    return lst[:pos]+lst[:pos-1:-1]

lst=[1,2,3,4,5,6]
pos=3

result=reverse_from_position(lst,pos)

print("Output:",result)