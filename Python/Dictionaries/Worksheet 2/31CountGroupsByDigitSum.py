"""31. Count Groups by Digit Sum
Group numbers by the sum of their digits and report the size of the largest group.
Input: nums = [11, 20, 12, 21, 3]
Expected Output: 2"""

nums = [11, 20, 12, 21, 3]

groups = {}

for num in nums:
    digit_sum = sum(int(d) for d in str(num))
    
    if digit_sum not in groups:
        groups[digit_sum] = []
    
    groups[digit_sum].append(num)

# find largest group size
max_size = max(len(group) for group in groups.values())

print(max_size)