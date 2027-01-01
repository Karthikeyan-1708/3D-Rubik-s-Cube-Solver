import cv2
import time
from flask import Flask, Response, jsonify, request
from flask_cors import CORS
from Detector import detect_stickers

app = Flask(__name__)
CORS(app)

STREAM_URL = "http://10.166.115.101:8080/video"
#STREAM_URL = 0
REQUIRED = "WYGBOR"
cap = cv2.VideoCapture(STREAM_URL)
latest_stickers = []

def open_cap():
    c = cv2.VideoCapture(STREAM_URL)
    c.set(cv2.CAP_PROP_BUFFERSIZE, 1)
    return c

cap = open_cap()

def gen_frames():
    global cap, latest_stickers
    while True:
        if not cap or not cap.isOpened():
            cap = open_cap()
            time.sleep(0.2)
            continue

        ok, frame = cap.read()
        if not ok or frame is None:
            cap.release()
            cap = None
            time.sleep(0.2)
            continue

        stickers, overlay = detect_stickers(frame)
        latest_stickers = stickers
        ok_jpg, jpg = cv2.imencode(".jpg", overlay)
        if not ok_jpg:
            continue
        yield (b"--frame\r\nContent-Type: image/jpeg\r\n\r\n" + jpg.tobytes() + b"\r\n")

@app.get("/frame")
def video_feed():
    return Response(gen_frames(), mimetype="multipart/x-mixed-replace; boundary=frame")

@app.get("/capture")
def capture_face():
    if len(latest_stickers) != 9 or "?" in latest_stickers:
        return jsonify({"error": "Align cube; unknown sticker detected"}), 400
    return jsonify({"stickers": latest_stickers})

@app.post("/validate")
def validate_cube():
    state = (request.get_json(silent=True) or {}).get("state", "")
    if len(state) != 54 or any(c not in REQUIRED for c in state):
        return jsonify({"valid": False, "error": "Need 54 valid stickers"}), 400
    bad = [f"{c}:{state.count(c)}" for c in REQUIRED if state.count(c) != 9]
    if bad:
        return jsonify({"valid": False, "error": "Count mismatch: " + ", ".join(bad)}), 400
    return jsonify({"valid": True, "state": state})

if __name__ == "__main__":
    app.run(port=5000, threaded=True)
