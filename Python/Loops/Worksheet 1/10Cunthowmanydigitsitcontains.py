# 10.Input a number and count how many digits it contains, using only arithmetic and loops.

num = int(input("Enter the Number: "))

count = 0

while int(num) != 0:
    count = count + 1
    num /= 10

print(count)
    