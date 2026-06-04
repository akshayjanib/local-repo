# 11. Enter a 16-bit value and print if parity (number of 1s) is even or odd.

value = 0xAAAA

ones = bin(value).count("1")

if ones % 2 == 0:
    print("Parity: Even")
else:
    print("Parity: Odd")