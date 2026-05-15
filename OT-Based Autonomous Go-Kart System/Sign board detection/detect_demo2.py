from ultralytics import YOLO

# Class names
CLASSES = {
    0: "Computing Faculty",
    1: "Business Faculty",
    2: "Engineering Faculty"
}

# Load model
model = YOLO(r"runs/detect/sign_model-2/weights/best.pt")

# Image path
image_path = r"dataset\images\train\engineering_0034.jpg"

# Detect
results = model(image_path)

# Print output
for r in results:
    for box in r.boxes:
        cls_id = int(box.cls[0])
        conf = float(box.conf[0])

        print(f"Detected: {CLASSES[cls_id]}")
        print(f"Confidence: {conf:.2f}")
