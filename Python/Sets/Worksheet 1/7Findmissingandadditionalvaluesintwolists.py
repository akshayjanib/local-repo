# 7. Python - Find missing and additional values in two lists

# Story:
# You compared last week's and this week's homework lists.
# What's missing and what's new?

# Sample Input:
# old_hw = ["math", "science", "art"]
# new_hw = ["math", "history", "science"]

# Sample Output:
# Missing: art
# Additional: history

# Tip:
# Use set difference to find missing and additional items.

old_hw = ["math", "science", "art"]
new_hw = ["math", "history", "science"]

missing = set(old_hw) - set(new_hw)
additional = set(new_hw) - set(old_hw)

print("Missing:", list(missing)[0])
print("Additional:", list(additional)[0])

