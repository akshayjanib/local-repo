# 12. Find Close Matches for a String in a List

# Input:
# target = "apple"
# words = ["apply", "apples", "ape", "maple"]

# Expected Output:
# Close matches: ['apply', 'apples']

from difflib import get_close_matches

target = "apple"

words = ["apply", "apples", "ape", "maple"]

matches = get_close_matches(target, words)

print("Close matches:", matches)