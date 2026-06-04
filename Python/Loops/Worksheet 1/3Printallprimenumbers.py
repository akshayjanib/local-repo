#3.Using only loops, print all prime numbers between 2 and n (n is user input).

n = int(input("Enter the Number: "))

prime = True

for i in range(2,n+1):
    prime = True
    for j in range(2,i):
            if i % j == 0:
                prime = False
                break
    if prime:
        print(i)
