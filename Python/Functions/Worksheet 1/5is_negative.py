# 5.Question: Write a function is_negative(number) that returns True if the number is negative, else False.
# Sample data:
# print(is_negative(-7))
# print(is_negative(0))
# Expected output:
# True
# False

def is_negative(num):
    if num < 0:
        return True
    else:
        return False

print(is_negative(-7))
print(is_negative(0))