"""13. The Shape Family: Hierarchies for Area and Perimeter
Scenario: Simulate a graphics editor: various shapes with their own formulas.
What you'll learn:
Creating class hierarchies
Overriding methods for specialized behavior
Task: Write a Shape base class, then subclasses for Circle, Triangle, and Square, each with its own area/perimeter.
Example: If you create a Triangle with base 6 and height 4 and call area():
Expected Output: 12.0"""

class Shape:
    pass

class Circle(Shape):
    def __init__(self, radius):
        self.radius = radius

    def area(self):
        return 3.14 * self.radius * self.radius

    def perimeter(self):
        return 2 * 3.14 * self.radius


class Square(Shape):
    def __init__(self, side):
        self.side = side

    def area(self):
        return self.side * self.side

    def perimeter(self):
        return 4 * self.side


class Triangle(Shape):
    def __init__(self, base, height):
        self.base = base
        self.height = height

    def area(self):
        return 0.5 * self.base * self.height

    def perimeter(self):
        return "Need 3 sides to calculate"


t = Triangle(6, 4)
print(t.area())