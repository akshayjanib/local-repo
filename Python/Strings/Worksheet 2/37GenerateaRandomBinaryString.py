# 37. Generate a Random Binary String

# Input:
# Length = 8

# Expected Output:
# Example: "10101001"

import random

length = 8

binary_string = ''.join(random.choice('01') for _ in range(length))

print(binary_string)