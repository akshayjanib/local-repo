# 38. Description: Check if a specified value is present
# in any of the inner tuples in a tuple of tuples.

# Input:
# t = (('Red', 'White', 'Blue'),
#      ('Green', 'Pink', 'Purple'),
#      ('Orange', 'Yellow', 'Lime'))
# Check: 'White'

# Output:
# True

t = (
    ('Red', 'White', 'Blue'),
    ('Green', 'Pink', 'Purple'),
    ('Orange', 'Yellow', 'Lime')
)

found = False

for inner in t:

    if 'White' in inner:
        found = True

print(found)

