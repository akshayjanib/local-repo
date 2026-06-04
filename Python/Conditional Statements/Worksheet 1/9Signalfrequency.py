# 9. Enter a signal frequency (Hz). Print "Low Band", "Mid Band", "High Band", or "Out of Range".

freq = 8000

if freq < 1000:
    print("Low Band")
elif 1000 <= freq <= 9999:
    print("Mid Band")
elif 10000 <= freq <= 99999:
    print("High Band")
else:
    print("Out of Range")