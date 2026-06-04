# 24. Generate All Valid IP Addresses from a String

# Input:
# "25525511135"

# Expected Output:
# ['255.255.11.135', '255.255.111.35']

def valid(part):
    return str(int(part)) == part and 0 <= int(part) <= 255

s = "25525511135"

result = []

for i in range(1, 4):
    for j in range(i + 1, i + 4):
        for k in range(j + 1, j + 4):

            p1 = s[:i]
            p2 = s[i:j]
            p3 = s[j:k]
            p4 = s[k:]

            if all([p1, p2, p3, p4]) and \
               valid(p1) and valid(p2) and \
               valid(p3) and valid(p4):

                result.append(
                    f"{p1}.{p2}.{p3}.{p4}"
                )

print(result)