"""18. Enhanced Stack: Show Me What’s Inside
Scenario: See the current state of the stack—great for debugging.
What you'll learn:
Extending existing classes
Useful methods for state visibility
Task: Add a display method to your Stack class to show its elements.
Example: Push 1, then 2; display stack.
Expected Output: [1, 2]"""

class Stack:
    def __init__(self):
        self.items = []

    def push(self, value):
        self.items.append(value)

    def pop(self):
        return self.items.pop()

    def display(self):
        print(self.items)

s = Stack()
s.push(1)
s.push(2)

s.display()