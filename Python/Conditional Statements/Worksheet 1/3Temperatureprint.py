# 3. Enter a temperature and print "Overheat" (>75°C), "Normal" (25–75°C), or "Low Temp" (<25°C).

temp = 18

if temp > 75:
    print("Overheat")
elif 25 <= temp <= 75:
    print("Normal")
else:
    print("Low Temp")