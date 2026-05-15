from ultralytics import YOLO

model = YOLO('yolov8n.pt')

model.train(
    data='dataset/data.yaml',
    epochs=50,
    imgsz=640,
    batch=8,
    device='cpu',
    name='sign_model'
)

print("✅ Done! Model: runs/detect/sign_model/weights/best.pt")