# 7. What happens if you try to use a list as a dictionary key? Why?

# Lists are mutable objects
# Mutable objects cannot be dictionary keys

# This gives error
my_dict = {[1, 2]: "Python"}