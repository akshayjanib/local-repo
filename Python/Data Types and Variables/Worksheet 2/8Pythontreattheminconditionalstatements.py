# 8. What is the difference between None, 0, False, and "" in Python? 
#Are they the same or different as variables? How does Python treat them in conditional statements?

a = None     # Represents no value
b = 0        # Integer zero
c = False    # Boolean false
d = ""       # Empty string

# All are treated as False in conditions
print(bool(a))
print(bool(b))
print(bool(c))
print(bool(d))