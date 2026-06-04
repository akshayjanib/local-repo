"""Task: Write a Python program to count the number of strings where the string length is 2 or more and the first and last character are the same from a given list of strings.
Sample input: ['abc', 'xyz', 'aba', '1221']
Output: 2"""

strings=['abc','xyz','aba','1221']

count=0
for s in strings:
    if len(s)>2 and s[0]==s[-1]:
        count+=1
        
print("Output:",count)        