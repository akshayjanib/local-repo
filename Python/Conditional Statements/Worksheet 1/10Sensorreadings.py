# 10. Given three sensor readings, print "Majority High" if at least two readings are above a threshold.

a = 40
b = 65
c = 70
threshold = 50

count = (a > threshold) + (b > threshold) + (c > threshold)

if count >= 2:
    print("Majority High")
else:
    print("Majority Low")