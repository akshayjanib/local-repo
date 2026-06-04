"""4. Shape Shifters: Mastering Class Inheritance
Scenario:
Imagine you’re building a drawing tool. You have a general Shape, but want to specialize it into Circle and Square.
What you'll learn:
The basics of inheritance
How subclasses can extend or override parent class functionality
Task: Log Session a Shape class with a method called draw(). Inherit and customize in Circle and Square.
Example: If you create a Circle and ask it to draw():
Expected Output: Drawing a circle"""

class shape:
    def draw(self):
        print("Drawing a shape")
class circle(shape):
    def draw(self):
        print("Drawing a circle")

class square(shape):
    def draw(self):
        print("Drwaing a square")
        
c=circle()
s=square()

s.draw()
c.draw()
        
        
        
    