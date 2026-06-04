"""29. Check if Binary Representations of Two Numbers are Anagrams
Given two numbers, check if their binary representations are anagrams (same bits, just shuffled).
Input: num1 = 5, num2 = 6
Expected Output: False"""

num1 = 5
num2 = 6

bin1 = bin(num1)[2:]   # remove '0b'
bin2 = bin(num2)[2:]

if sorted(bin1) == sorted(bin2):
    print(True)
else:
    print(False)