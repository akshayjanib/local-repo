# 15. How does variable assignment differ between mutable and immutable objects? Illustrate with an example.

# Mutable example
a = [1, 2]
b = a

a.append(3)

print(a)
print(b)

# Both change because list is mutable


# Immutable example
x = 10
y = x

x = 20

print(x)
print(y)

# y does not change because integers are immutable