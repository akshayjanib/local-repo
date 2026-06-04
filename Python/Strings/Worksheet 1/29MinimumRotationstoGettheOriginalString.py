# 29. Minimum Rotations to Get the Original String

# Input:
# "abcde"

# Expected Output:
# 5

string = "abcde"

rotated = string
count = 0

while True:
    rotated = rotated[1:] + rotated[0]
    count += 1

    if rotated == string:
        break

print(count)