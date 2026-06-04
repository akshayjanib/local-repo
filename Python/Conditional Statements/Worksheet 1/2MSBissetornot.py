# 2. Take an 8-bit register value and print if the MSB (most significant bit) is set or not.

reg = 0b10010010

if reg & (1 << 7):
    print("MSB set")
else:
    print("MSB not set")