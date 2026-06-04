"""Task: Write a Python function to find the maximum sum sub-sequence in a list (sub-sequence, not necessarily contiguous).
Sample input: [2, -1, 2, 3, 4, -5]
Output: 11
(The maximum sum subsequence is 2 + 2 + 3 + 4)"""

ls = [2, -1, 2, 3, 4, -5]

positive_numbers = []
for x in ls:
    if x > 0:
        positive_numbers.append(x)

max_sum = sum(positive_numbers)

print("Positive numbers in subsequence:", positive_numbers)
print("Maximum sum:", max_sum)