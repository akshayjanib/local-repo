"""ask: Write a Python function to find the length of the longest increasing sub-sequence in a list of numbers.
Sample input: [10, 22, 9, 33, 21, 50, 41, 60, 80]
Output: 6
(The longest increasing subsequence is [10, 22, 33, 50, 60, 80])"""

def longest_increasing_subsequence(arr):
    n = len(arr)
    dp = [1] * n   

    for i in range(n):
        for j in range(i):
            if arr[i] > arr[j]:
                dp[i] = max(dp[i], dp[j] + 1)

    return max(dp)

arr = [10, 22, 9, 33, 21, 50, 41, 60, 80]

print("Output:", longest_increasing_subsequence(arr))