"""Task: Write a Python function to find the longest common subsequence between two lists.
Sample input: [1, 3, 4, 1, 2, 3, 4, 1], [3, 4, 1, 2, 1, 3]
Output: [3, 4, 1, 3]"""

def longest_common_subsequence(lst1, lst2):
    m, n = len(lst1), len(lst2)
    dp = [[[] for _ in range(n+1)] for _ in range(m+1)]
    
    for i in range(m):
        for j in range(n):
            if lst1[i] == lst2[j]:
                dp[i+1][j+1] = dp[i][j] + [lst1[i]]
            else:
                dp[i+1][j+1] = max(dp[i][j+1], dp[i+1][j], key=len)
    
    return dp[m][n]

lst1 = [1, 3, 4, 1, 2, 3, 4, 1]
lst2 = [3, 4, 1, 2, 1, 3]
print(longest_common_subsequence(lst1, lst2))