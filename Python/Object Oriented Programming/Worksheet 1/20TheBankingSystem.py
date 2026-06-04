"""20. The Banking System: Managing Accounts with OOP
Scenario: Simulate a simple bank system: create accounts, deposit, withdraw, and check balances.
What you'll learn:
Using classes for real-life simulations
Method design and data encapsulation
Task: Log Session a BankAccount class with methods for deposit, withdraw, and balance check.
Example: Start with balance 1000, deposit 500, withdraw 300, show balance.
Expected Output: 1200"""

class BankAccount:
    def __init__(self, balance):
        self.balance = balance

    def deposit(self, amount):
        self.balance += amount

    def withdraw(self, amount):
        self.balance -= amount

    def check_balance(self):
        return self.balance


acc = BankAccount(1000)
acc.deposit(500)
acc.withdraw(300)
print(acc.check_balance())