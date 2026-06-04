# 47. Remove Redundant Substrings from a List

# Input:
# ["hellohello", "world", "testtesttest"]

# Expected Output:
# ['hello', 'world', 'test']

strings = ["hellohello", "world", "testtesttest"]

result = []

for s in strings:

    for size in range(1, len(s) + 1):
        part = s[:size]

        if part * (len(s) // size) == s and len(s) % size == 0:
            result.append(part)
            break

print(result)