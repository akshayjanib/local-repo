"""36. Scoring Matrix Using Dictionary
Build a scoring matrix for students and subjects using a dictionary.
Input: students = ['A', 'B'], subjects = ['math', 'sci'], scores = [[90, 80], [85, 95]]
Expected Output: {'A': {'math': 90, 'sci': 80}, 'B': {'math': 85, 'sci': 95}}"""


students = ['A', 'B']
subjects = ['math', 'sci']
scores = [[90, 80], [85, 95]]

result = {}

for i in range(len(students)):
    result[students[i]] = {}
    
    for j in range(len(subjects)):
        result[students[i]][subjects[j]] = scores[i][j]

print(result)