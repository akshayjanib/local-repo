"""28. Print Anagrams Together Using List and Dictionary
Group words that are anagrams together from a list (all the jumbled twins in one basket).
Input: words = ['listen', 'silent', 'enlist', 'hello', 'ohlle']
Expected Output: [['listen', 'silent', 'enlist'], ['hello', 'ohlle']]"""

words = ['listen', 'silent', 'enlist', 'hello', 'ohlle']

result = {}

for word in words:
    key = ''.join(sorted(word))  # sorted form
    
    if key not in result:
        result[key] = []
    
    result[key].append(word)

print(list(result.values()))