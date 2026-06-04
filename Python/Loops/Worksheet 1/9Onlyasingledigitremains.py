#9.Take an integer and, using only loops, sum its digits repeatedly until only a single digit remains.
#Example: 9875 → 9+8+7+5=29 → 2+9=11 → 1+1=2

num = int(input("Enter the Number: "))
sum = 0
while not(num >= 0 and num <= 9):
    while int(num):
        sum = sum + int(num%10)
        # print(sum, end=" ")
        num /= 10
    num = sum
    sum = 0
print(int(num))
