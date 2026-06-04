"""18. Invert the Nest
Given a nested dictionary of students and their subjects, flip it so that subjects are outer keys and students are inside.
Input: d = {'math': {'john': 90, 'jane': 80}, 'science': {'john': 85, 'jane': 95}}
Expected Output: {'john': {'math': 90, 'science': 85}, 'jane': {'math': 80, 'science': 95}}"""

d = {
    'math': {'john': 90, 'jane': 80},
    'science': {'john': 85, 'jane': 95}
}

result = {}

for subject, students in d.items():
    for student, marks in students.items():
        if student not in result:
            result[student] = {}
        result[student][subject] = marks

print(result)