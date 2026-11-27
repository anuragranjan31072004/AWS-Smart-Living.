import json
import logging
from datetime import datetime, timezone

logger = logging.getLogger()
logger.setLevel(logging.INFO)

def lambda_handler(event, context):
    required = ("device_id", "temperature_c", "air_quality_raw", "presence")
    if not isinstance(event, dict):
        raise ValueError("Expected a JSON object")
    missing = [k for k in required if k not in event]
    if missing:
        raise ValueError("Missing fields: " + ", ".join(missing))
    presence = str(event["presence"]).upper()
    if presence not in {"HOME", "AWAY", "UNKNOWN"}:
        presence = "UNKNOWN"
    record = {
        "received_at": datetime.now(timezone.utc).isoformat(),
        "device_id": str(event["device_id"]),
        "temperature_c": float(event["temperature_c"]),
        "air_quality_raw": int(event["air_quality_raw"]),
        "presence": presence,
        "smoke_alert": bool(event.get("smoke_alert", False)),
        "relay_on": bool(event.get("relay_on", False))
    }
    logger.info(json.dumps(record))
    return {"ok": True, "device_id": record["device_id"]}
