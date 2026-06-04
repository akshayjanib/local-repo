"""4. Robot Warehouse - Fast Inventory Sum
A robot does inventory at the end of the day and must tell the boss the total number of items, not just per item. What’s the fastest way for the
robot to add up all item counts in the warehouse?
Input: inventory = {'box': 30, 'crate': 22, 'pallet': 8}
Expected Output: Total items in warehouse: 60"""

inventory={'box':30,'crate':22,'pallet':8}
total=0
for value in inventory.values():
    total+=value
print("Total items in warehouse:",total)    
    