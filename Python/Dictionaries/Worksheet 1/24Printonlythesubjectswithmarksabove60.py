# 24. Print only the subjects with marks above 60

# Sample Input:
# scores = {'math': 75, 'science': 55, 'english': 82}

# Expected Output:
# math
# english

scores = {
    'math': 75,
    'science': 55,
    'english': 82
}

for subject, mark in scores.items():
    if mark > 60:
        print(subject)