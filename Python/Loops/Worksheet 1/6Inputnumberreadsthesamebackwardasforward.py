# 6. Check if the input number reads the same backward as forward, using only loops and arithmetic.

n = 121
temp = n
reverse = 0

while temp > 0:
    digit = temp % 10
    reverse = reverse * 10 + digit
    temp //= 10

if n == reverse:
    print("Palindrome")
else:
    print("Not Palindrome")