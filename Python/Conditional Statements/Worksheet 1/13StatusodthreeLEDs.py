# 13. Given the status of three LEDs (on/off as 1/0), print which LEDs are ON.

led1 = 0
led2 = 1
led3 = 0

if led1:
    print("LED1 ON")

if led2:
    print("LED2 ON")

if led3:
    print("LED3 ON")

if not (led1 or led2 or led3):
    print("All LEDs off")