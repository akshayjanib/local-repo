# 16. Input an integer and count how many times 0 appears in it (no strings or lists).

n = 10020030
count = 0

while n > 0:
    if n % 10 == 0:
        count += 1
    n //= 10

print(count)