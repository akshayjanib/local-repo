# 17. Remove key 'math' from marks

# Sample Input:
# marks = {'math': 80, 'science': 85}

# Expected Output:
# {'science': 85}

marks = {'math': 80, 'science': 85}

del marks['math']

print(marks)