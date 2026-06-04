# 14. Add a key 'status' with value 'active'
# only if it doesn't exist

# Sample Input:
# user = {'name': 'Riya'}

# Expected Output:
# {'name': 'Riya', 'status': 'active'}

user = {'name': 'Riya'}

if 'status' not in user:
    user['status'] = 'active'

print(user)