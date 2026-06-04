#5.Take an integer input and print its digits in reverse order (don’t use slicing or strings).

num = int(input("Enter the Number: "))

while int(num) != 0:
    print(int(num%10), end="")
    num /= 10
print()