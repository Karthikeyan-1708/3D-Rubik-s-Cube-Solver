
import cv2
import numpy as np

# HSV COLOR RANGES

HSV_RANGES = {
    "W": [((0, 0, 165), (180, 55, 255))],
    "Y": [((20, 90, 120), (38, 255, 255))],
    "G": [((39, 70, 60), (88, 255, 255))],
    "B": [((92, 85, 50), (132, 255, 255))],
    "O": [((5, 110, 110), (19, 255, 255))],
    "R": [
        ((0, 110, 80), (4, 255, 255)),
        ((168, 90, 70), (180, 255, 255))
    ],
}

BGR_PREVIEW = {
    "W": (240, 240, 240),
    "Y": (0, 225, 255),
    "G": (0, 190, 0),
    "B": (220, 90, 0),
    "O": (0, 130, 255),
    "R": (0, 0, 220),
    "?": (255, 255, 255)
}


# COLOR CLASSIFICATION 

def classify_hsv_patch(hsv_patch):

    h, w, _ = hsv_patch.shape
    total = float(h * w)

    best_label = "?"
    best_ratio = 0.0

    for label, ranges in HSV_RANGES.items():

        mask = np.zeros((h, w), dtype=np.uint8)

        for low, high in ranges:

            mask |= cv2.inRange(
                hsv_patch,
                np.array(low, np.uint8),
                np.array(high, np.uint8)
            )

        ratio = cv2.countNonZero(mask) / total

        if ratio > best_ratio:
            best_ratio = ratio
            best_label = label

    # White fallback
    if best_ratio < 0.25:

        mean_s = float(hsv_patch[:, :, 1].mean())
        mean_v = float(hsv_patch[:, :, 2].mean())

        if mean_s < 50 and mean_v > 150:
            return "W"

    return best_label


# STICKER DETECTION
# FIXED SQUARE

def detect_stickers(frame):
    frame = cv2.flip(frame, 1)  # 1 = horizontal mirror

    height, width = frame.shape[:2]

    # Fixed square ROI (no perspective transformation)
    size = int(min(width, height) * 0.65)

    x1 = (width - size) // 2
    y1 = (height - size) // 2

    x2 = x1 + size
    y2 = y1 + size

    roi = frame[y1:y2, x1:x2]

    hsv = cv2.cvtColor(roi, cv2.COLOR_BGR2HSV)

    cell_size = size // 3

    # Sample inner sticker area
    pad = int(cell_size * 0.22)

    cube_state = []

    overlay = frame.copy()

    for r in range(3):
        for c in range(3):

            sx1 = c * cell_size + pad
            sx2 = (c + 1) * cell_size - pad

            sy1 = r * cell_size + pad
            sy2 = (r + 1) * cell_size - pad

            patch = hsv[sy1:sy2, sx1:sx2]

            label = classify_hsv_patch(patch)

            cube_state.append(label)

            # Sticker center
            cx = x1 + (c + 0.5) * cell_size
            cy = y1 + (r + 0.5) * cell_size

            px, py = int(cx), int(cy)

            color = BGR_PREVIEW.get(label, (255, 255, 255))

            cv2.circle(
                overlay,
                (px, py),
                16,
                color,
                -1
            )

            cv2.circle(
                overlay,
                (px, py),
                16,
                (20, 20, 20),
                2
            )

            cv2.putText(
                overlay,
                label,
                (px - 7, py + 6),
                cv2.FONT_HERSHEY_SIMPLEX,
                0.6,
                (0, 0, 0),
                2
            )

    # Draw fixed square boundary
    cv2.rectangle(
        overlay,
        (x1, y1),
        (x2, y2),
        (255, 0, 0),
        2
    )

    # Display detected state
    cv2.putText(
        overlay,
        "Cube: " + "".join(cube_state),
        (16, 36),
        cv2.FONT_HERSHEY_SIMPLEX,
        0.8,
        (255, 255, 255),
        2
    )

    return cube_state, overlay


def main():

    url = "http://10.166.115.101:8080/video"

    cap = cv2.VideoCapture(url)

    if not cap.isOpened():
        raise RuntimeError("Could not open webcam.")

    print("Controls: [SPACE] print face string, [q] quit")

    last_stickers = []

    while True:

        ret, frame = cap.read()

        if not ret:
            break

        stickers, overlay = detect_stickers(frame)

        last_stickers = stickers

        cv2.imshow("Rubik's Cube Detector", overlay)

        key = cv2.waitKey(1) & 0xFF

        if key == ord("q"):
            break

        elif key == ord(" "):

            print("\nFace string:", "".join(last_stickers))

            for i in range(0, 9, 3):
                print(last_stickers[i:i + 3])

    cap.release()
    cv2.destroyAllWindows()


if __name__ == "__main__":
    main()
