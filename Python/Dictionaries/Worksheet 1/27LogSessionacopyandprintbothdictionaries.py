# 27. Copy original dictionary.
# Change 'car' in the copy to 'green'.

# Expected Output:
# Original remains unchanged.

original = {
    'car': 'red',
    'bike': 'blue'
}

copy_dict = original.copy()

copy_dict['car'] = 'green'

print("Original:", original)
print("Copy:", copy_dict)