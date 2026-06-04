# 10. Generate Random Strings Until a Target String is Formed

# Input:
# target = "abc"

# Expected Output:
# Randomly generated 'abc' after N attempts

import random
import string

target = "abc"

attempts = 0

while True:

    attempts += 1

    generated = ''.join(random.choice(string.ascii_lowercase)
                        for _ in range(len(target)))

    if generated == target:

        print(f"Randomly generated '{target}' after {attempts} attempts")
        break