import cv2
from ultralytics import YOLO

# ── ඔයාගේ exact model path ───────────────────────
MODEL_PATH = r"C:\Users\Tayana Randeeepa\Desktop\boards\runs\detect\sign_model-2\weights\best.pt"
CONFIDENCE = 0.70

CLASSES = {
    0: {"name": "Computing Faculty",   "color": (255, 180, 0)},
    1: {"name": "Business Faculty",    "color": (0, 200, 100)},
    2: {"name": "Engineering Faculty", "color": (0, 180, 255)},
}

print("Loading model...")
model = YOLO(MODEL_PATH)
print("✅ Model loaded!")

cap = cv2.VideoCapture(0)
cap.set(cv2.CAP_PROP_FRAME_WIDTH,  1280)
cap.set(cv2.CAP_PROP_FRAME_HEIGHT, 720)

confirm_count = 0
last_cls      = None
CONFIRM_NEED  = 8

print("📷 Camera started — press Q to quit")

while True:
    ret, frame = cap.read()
    if not ret:
        break

    results = model(frame, verbose=False)[0]

    best_cls  = None
    best_conf = 0.0

    for box in results.boxes:
        conf   = float(box.conf[0])
        cls_id = int(box.cls[0])

        if conf < CONFIDENCE:
            continue

        info  = CLASSES[cls_id]
        color = info["color"]

        x1, y1, x2, y2 = map(int, box.xyxy[0])
        cv2.rectangle(frame, (x1, y1), (x2, y2), color, 3)

        label = f"{info['name']}  {conf:.0%}"
        (tw, th), _ = cv2.getTextSize(
            label, cv2.FONT_HERSHEY_SIMPLEX, 0.7, 2)
        cv2.rectangle(frame,
            (x1, y1-th-12), (x1+tw+8, y1), color, -1)
        cv2.putText(frame, label,
            (x1+4, y1-6),
            cv2.FONT_HERSHEY_SIMPLEX, 0.7, (0,0,0), 2)

        if conf > best_conf:
            best_conf = conf
            best_cls  = cls_id

    # Confirmation counter
    if best_cls is not None and best_cls == last_cls:
        confirm_count += 1
    else:
        confirm_count = 0
        last_cls      = best_cls

    # Confirmed!
    if confirm_count >= CONFIRM_NEED and best_cls is not None:
        info = CLASSES[best_cls]
        cv2.rectangle(frame, (0, 0), (frame.shape[1], 70),
                      (0, 200, 0), -1)
        cv2.putText(frame,
            f"CONFIRMED: {info['name']}",
            (20, 48),
            cv2.FONT_HERSHEY_SIMPLEX, 1.3, (255,255,255), 3)

    # HUD
    hud = f"Detecting... | Confirm: {confirm_count}/{CONFIRM_NEED}"
    cv2.rectangle(frame,
        (0, frame.shape[0]-36),
        (frame.shape[1], frame.shape[0]),
        (30,30,30), -1)
    cv2.putText(frame, hud,
        (10, frame.shape[0]-10),
        cv2.FONT_HERSHEY_SIMPLEX, 0.65, (200,200,200), 1)

    cv2.imshow("Sign Detection Demo", frame)

    if cv2.waitKey(1) & 0xFF == ord('q'):
        break

cap.release()
cv2.destroyAllWindows()