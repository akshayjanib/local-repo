# 18. Use .pop() to remove 'name'
# and print the value removed

# Sample Input:
# info = {'name': 'Amit', 'city': 'Pune'}

# Expected Output:
# Amit

info = {
    'name': 'Amit',
    'city': 'Pune'
}

removed = info.pop('name')

print(removed)
print(info)