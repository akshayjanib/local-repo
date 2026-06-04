"""17. Shopping Cart: OOP for Online Stores
Scenario:
Simulate adding/removing items and computing the bill in an online store.
What you'll learn:
Real-world application of classes
Encapsulation and methods
Task:
Design a ShoppingCart class with add, remove, and total methods.
Example:
Add "Book" (2 * 200) and "Pen" (5 * 20); show total.
Expected Output: 500"""

class ShoppingCart:
    def __init__(self):
        self.total_price = 0

    def add(self, price, quantity):
        self.total_price += price * quantity

    def remove(self, price, quantity):
        self.total_price -= price * quantity

    def total(self):
        return self.total_price

cart = ShoppingCart()

cart.add(200, 2)   
cart.add(20, 5)    

print(cart.total())