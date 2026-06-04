# 8. Print all subjects and marks from this dictionary

# Sample Input:
# student = {'math': 90, 'english': 88, 'science': 92}

student = {
    'math': 90,
    'english': 88,
    'science': 92
}

for subject, mark in student.items():
    print(subject, mark)