"""16. The Linked List: Chain Reaction
Scenario: Store and process data efficiently, like songs in a playlist.
What you'll learn:
Building a linked list from scratch
Understanding nodes and pointers
Task: Write a LinkedList class with insert, delete, and display.
Example: Add 10, then 20, and display list.earn
Expected Output: 10 -> 20"""

class Node:
    def __init__(self, data):
        self.data = data
        self.next = None

class LinkedList:
    def __init__(self):
        self.head = None

    def insert(self, data):
        new = Node(data)
        if not self.head:
            self.head = new
        else:
            temp = self.head
            while temp.next:
                temp = temp.next
            temp.next = new

    def display(self):
        temp = self.head
        while temp:
            print(temp.data, end=" -> ")
            temp = temp.next


ll = LinkedList()
ll.insert(10)
ll.insert(20)

ll.display()