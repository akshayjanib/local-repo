"""9. Polymorphism in the Real World: Area of Shapes
Scenario: You're making a geometry tool. Different shapes need to compute area, but each does it differently.
What you'll learn: Polymorphism: different classes, same interface
Practical OOP design patterns
Task: Log Session a Shape base class with an area() method, then implement it differently in Circle and Square.
Example: If you create a Square with side 4 and call area():
Expected Output: 16"""

class Shape:
    def area(self):
        pass
class Circle(Shape):
    def __init__(self,radius):
        self.radius=radius
        
    def area(self):
        return 3.14*self.radius*self.radius
    
class Square(Shape):
    def __init__(self,side):
        self.side=side
        
    def area(self):
        return self.side*self.side
    
s=Square(4)
print(s.area()) 

    
    
                