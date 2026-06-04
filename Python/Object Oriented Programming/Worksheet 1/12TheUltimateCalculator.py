"""12. The Ultimate Calculator: Basic Arithmetic by OOP
Scenario: Build your own pocket calculator with class-based design.
What you'll learn:
Encapsulating operations in methods
Using OOP for real utilities
Task: Log Session a Calculator class with methods for add, subtract, multiply, and divide.
Example: Adding 4 and 5, then dividing 10 by 2:
Expected Output: 9 5.0"""

class Calculator:
    def __init__(self,a,b):
        self.a=a
        self.b=b
    def add(self):
        return self.a+self.b
    
    def sub(self):
        return self.a-self.b
    
    def mul(self):
        return self.a*self.b
    
    def div(self):
        return self.a/self.b
    
c1=Calculator(4,5)    
print(c1.add())

c2=Calculator(10,2)
print(c2.div())

        