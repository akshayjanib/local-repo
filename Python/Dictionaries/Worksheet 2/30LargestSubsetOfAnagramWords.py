"""30. Largest Subset of Anagram Words
Given a list of words, find the size of the largest subset where all are anagrams of each other.
Input: words = ['bat', 'tab', 'eat', 'tea', 'tan', 'nat']
Expected Output: 3"""

from collections import defaultdict

words = ['bat', 'tab', 'eat', 'tea', 'tan', 'nat']

groups = defaultdict(int)

for word in words:
    key = ''.join(sorted(word))
    groups[key] += 1

print(max(groups.values()))