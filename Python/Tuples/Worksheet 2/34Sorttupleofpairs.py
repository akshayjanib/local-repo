# 34. Description: Sort a tuple of (string, float) pairs
# by the float value in descending order.

# Input:
# t = (('item1', '12.20'), ('item2', '15.10'), ('item3', '24.5'))

# Output:
# [('item3', '24.5'), ('item2', '15.10'), ('item1', '12.20')]

t = (('item1', '12.20'), ('item2', '15.10'), ('item3', '24.5'))

result = sorted(t, key=lambda x: float(x[1]), reverse=True)

print(result)

