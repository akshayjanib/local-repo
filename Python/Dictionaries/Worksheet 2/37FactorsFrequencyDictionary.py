"""37. Factors Frequency Dictionary
Count the frequency of each factor for all numbers in a list using a dictionary.
Input: nums = [10, 15]
Expected Output: {1: 2, 2: 1, 5: 2, 10: 1, 3: 1, 15: 1}
"""

nums = [10, 15]

freq = {}

for num in nums:
    for i in range(1, num + 1):
        if num % i == 0:
            freq[i] = freq.get(i, 0) + 1

print(freq)