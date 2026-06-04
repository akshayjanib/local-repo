# 11. Increase every salary in salaries by 10%

# Sample Input:
# salaries = {'A': 20000, 'B': 30000}

salaries = {'A': 20000, 'B': 30000}

for key in salaries:
    salaries[key] *= 1.10

print(salaries)