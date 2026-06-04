"""19. Queue It Up: Fair Turn for All
Scenario: Manage waiting lines—like people in a ticket queue.
What you'll learn:
Implementing a queue (FIFO) in Python
Real-world queue management
Task: Build a Queue class with enqueue and dequeue methods.
Example: Enqueue 10, then 20; dequeue once.
Expected Output: 10"""


class Queue:
    def __init__(self):
        self.items = []

    def enqueue(self, value):
        self.items.append(value)

    def dequeue(self):
        return self.items.pop(0)


q = Queue()
q.enqueue(10)
q.enqueue(20)

print(q.dequeue())