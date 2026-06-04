# 15. Generate All Permutations of a String

# Input:
# "abc"

# Expected Output:
# ['abc', 'acb', 'bac', 'bca', 'cab', 'cba']

from itertools import permutations

string = "abc"

result = [''.join(p) for p in permutations(string)]

print(result)