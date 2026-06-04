# 17. Execute Code Stored in a String

# Input:
# "print(5+2)"

# Expected Output:
# 7

code = "print(5+2)"

exec(code)

# Warning:
# Never use exec() on untrusted user input.
# It can execute harmful code.