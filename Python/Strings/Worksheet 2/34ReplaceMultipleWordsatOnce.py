# 34. Replace Multiple Words at Once

# Input:
# String = "I like apples and bananas."
# Replace:
# {"apples": "oranges", "bananas": "grapes"}

# Expected Output:
# "I like oranges and grapes."

text = "I like apples and bananas."

replacements = {
    "apples": "oranges",
    "bananas": "grapes"
}

for old, new in replacements.items():
    text = text.replace(old, new)

print(text)