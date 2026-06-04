# 25. Convert Numeric Words to Actual Numbers

# Input:
# "I have one apple and two oranges."

# Expected Output:
# "I have 1 apple and 2 oranges."

text = "I have one apple and two oranges."

mapping = {
    "zero": "0",
    "one": "1",
    "two": "2",
    "three": "3",
    "four": "4",
    "five": "5",
    "six": "6",
    "seven": "7",
    "eight": "8",
    "nine": "9"
}

words = text.split()

result = []

for word in words:

    clean = word.strip(".,!?")

    if clean.lower() in mapping:
        word = word.replace(clean, mapping[clean.lower()])

    result.append(word)

print(" ".join(result))