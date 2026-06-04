"""14. Binary Find Tree: Smart Organization
Scenario: Organize data for fast searching, like contacts or scores.
What you'll learn:
Implementing data structures as classes
Recursion in OOP
Task: Build a BST class with methods for insertion and search.
Example: Insert numbers and search for 5.
Expected Output: True or False (depending on search)"""
class Node:
    def __init__(self, value):
        self.value = value
        self.left = None
        self.right = None

class BST:
    def __init__(self):
        self.root = None

    def insert(self, value):
        if self.root is None:
            self.root = Node(value)
            return
        
        current = self.root
        while True:
            if value < current.value:
                if current.left is None:
                    current.left = Node(value)
                    break
                else:
                    current = current.left
            else:
                if current.right is None:
                    current.right = Node(value)
                    break
                else:
                    current = current.right

    def search(self, value):
        current = self.root
        while current:
            if value == current.value:
                return True
            elif value < current.value:
                current = current.left
            else:
                current = current.right
        return False


# Example
tree = BST()
tree.insert(10)
tree.insert(5)
tree.insert(15)

print(tree.search(5))   # True