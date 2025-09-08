from fastapi import FastAPI, HTTPException
from pydantic import BaseModel
import paho.mqtt.publish as publish
import os

app = FastAPI()

MQTT_HOST = os.getenv("MQTT_HOST", "mosquitto")
MQTT_PORT = int(os.getenv("MQTT_PORT", 1883))

class Cmd(BaseModel):
    device_id: str
    command: str  # e.g., "ON" or "OFF"

@app.post("/api/v1/cmd")
async def send_cmd(cmd: Cmd):
    if cmd.command not in ("ON", "OFF"):
        raise HTTPException(status_code=400, detail="invalid command")
    topic = f"esp32/{cmd.device_id}/cmd"
    try:
        publish.single(topic, payload=cmd.command, hostname=MQTT_HOST, port=MQTT_PORT)
    except Exception as e:
        raise HTTPException(status_code=500, detail=str(e))
    return {"status": "sent", "topic": topic}

@app.get("/health")
async def health():
    return {"status": "ok"}
