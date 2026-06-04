"""11. Meet the Person: Calculate Age from Date of Birth
Scenario:
Log Session a birthday tracker! Determine someone's age from their date of birth.
What you'll learn:
Handling dates and calculating with them
Real-world use of classes
Task: Make a Person class and compute age.
Example: For a person born on 2000-05-25 (today is 2025-05-25):
Expected Output: Alice is 25 years old."""

class person:
    def __init__(self,name,birth_year):
        self.name=name
        self.birth_year=birth_year
        
    def age(self):
        current_year=2025
        return current_year-self.birth_year
    
p1=person("Alice",2000)    

print(p1.name,"is",p1.age(),"years old.")