import serial
import time
import pyttsx3
from queue import Queue
from threading import Thread

# ===== SERIAL SETUP =====
SERIAL_PORT = '/dev/cu.usbserial-A5069RR4'  # Mac port
BAUD_RATE = 115200
ser = serial.Serial(SERIAL_PORT, BAUD_RATE, timeout=1)
time.sleep(2)

# ===== TTS SETUP =====
engine = pyttsx3.init()
engine.setProperty('rate', 150)
engine.setProperty('volume', 1.0)

# ===== GESTURE QUEUE =====
gesture_queue = Queue()

# ===== THREAD TO RUN TTS =====
def tts_worker():
    while True:
        gesture = gesture_queue.get()  # Wait until gesture is available
        if gesture:
            print("Speaking:", gesture)
            engine.say(gesture)
            engine.runAndWait()  # Wait until speaking finished
        gesture_queue.task_done()  # Mark as done

# Start TTS thread
Thread(target=tts_worker, daemon=True).start()

# ===== MAIN SERIAL LISTENER =====
last_gesture = ""
print("Laptop audio listener started...")

while True:
    try:
        if ser.in_waiting:
            gesture = ser.readline().decode('utf-8').strip()
            if gesture and gesture != last_gesture:
                last_gesture = gesture
                gesture_queue.put(gesture)
                print("Received & Queued:", gesture)
    except Exception as e:
        print("Serial error:", e)
        time.sleep(1)