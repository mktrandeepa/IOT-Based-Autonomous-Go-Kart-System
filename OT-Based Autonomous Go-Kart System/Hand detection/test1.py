import cv2
from ultralytics import YOLO

# Model load
model = YOLO('best.pt')

# Laptop camera
cap = cv2.VideoCapture(0)

print("🚗 Started! Press 'q' to quit")

while True:
    ret, frame = cap.read()
    if not ret:
        break

    # Detect
    results = model(frame, conf=0.6, verbose=False)
    
    palm_detected = False

    for result in results:
        for box in result.boxes:
            label = model.names[int(box.cls[0])]
            conf = float(box.conf[0])
            
            if label == 'palm':
                palm_detected = True
                x1, y1, x2, y2 = map(int, box.xyxy[0])
                cv2.rectangle(frame, (x1,y1), (x2,y2), (0,0,255), 2)
                cv2.putText(frame, f"HAND {conf:.0%}",
                           (x1, y1-10),
                           cv2.FONT_HERSHEY_SIMPLEX,
                           0.8, (0,0,255), 2)

    # Status
    if palm_detected:
        status = "🛑 STOP!"
        color = (0, 0, 255)
    else:
        status = "✅ GO"
        color = (0, 255, 0)

    cv2.putText(frame, status, (10, 50),
                cv2.FONT_HERSHEY_SIMPLEX,
                1.2, color, 3)

    cv2.imshow('Go-Kart Test', frame)
    
    if cv2.waitKey(1) & 0xFF == ord('q'):
        break

cap.release()
cv2.destroyAllWindows()