from ultralytics import YOLO
import cv2

# Load YOLOv8 model
model = YOLO("yolov8n.pt")   # small + fast model

# Your phone's IP Webcam URL
url = "http://192.168.0.103:8080/video"
cap = cv2.VideoCapture(url)

while True:
    ret, frame = cap.read()
    if not ret:
        print("Could not read frame")
        break

    # Run YOLO detection
    results = model(frame, stream=True)

    car_count = 0

    for r in results:
        for box in r.boxes:
            cls = int(box.cls[0])
            if cls == 2:    # Class 2 = car
                car_count += 1

            # Draw bounding boxes
            cv2.rectangle(frame,
                          (int(box.xyxy[0][0]), int(box.xyxy[0][1])),
                          (int(box.xyxy[0][2]), int(box.xyxy[0][3])),
                          (0, 255, 0), 2)
            cv2.putText(frame, str(cls),
                        (int(box.xyxy[0][0]), int(box.xyxy[0][1]) - 10),
                        cv2.FONT_HERSHEY_SIMPLEX, 0.5, (0, 255, 0), 2)

    # Show car count on screen
    cv2.putText(frame, f"Cars: {car_count}", (20, 50),
                cv2.FONT_HERSHEY_SIMPLEX, 1, (0, 0, 255), 2)

    cv2.imshow("Traffic Camera", frame)

    if cv2.waitKey(1) == ord('q'):
        break

cap.release()
cv2.destroyAllWindows()