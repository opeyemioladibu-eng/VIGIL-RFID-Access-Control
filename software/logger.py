import csv
import json
from collections import Counter
from datetime import datetime
from pathlib import Path
import matplotlib.pyplot as plt
import serial

PORT = "COM3"        # Change to your actual COM port
BAUD = 115200
LOG_FILE = Path("access_log.csv")
CHART_FILE = Path("access_summary.png")


def ensure_header():
    if not LOG_FILE.exists():
        with LOG_FILE.open("w", newline="", encoding="utf-8") as f:
            csv.writer(f).writerow(["timestamp", "event", "details"])


def save_graph():
    if not LOG_FILE.exists():
        return

    counts = Counter()
    with LOG_FILE.open("r", encoding="utf-8") as f:
        reader = csv.DictReader(f)
        for row in reader:
            event = (row.get("event") or "").strip()
            if event:
                counts[event] += 1

    if not counts:
        print("No events logged yet — skipping graph.")
        return

    labels = list(counts.keys())
    values = list(counts.values())

    plt.figure(figsize=(8, 4.5))
    bars = plt.bar(labels, values)
    plt.title("Smart Access Checkpoint — Event Summary")
    plt.xlabel("Event Type")
    plt.ylabel("Count")
    plt.ylim(0, max(values) * 1.15)
    plt.xticks(rotation=20, ha="right")

    for bar in bars:
        height = bar.get_height()
        plt.text(
            bar.get_x() + bar.get_width() / 2,
            height,
            f"{int(height)}",
            ha="center",
            va="bottom",
        )

    plt.tight_layout()
    plt.savefig(CHART_FILE, dpi=150)
    print(f"Graph saved to {CHART_FILE.resolve()}")
    plt.show()


def main():
    ensure_header()
    print(f"Listening on {PORT} @ {BAUD} baud... (Ctrl+C to stop & plot graph)")

    try:
        with serial.Serial(PORT, BAUD, timeout=1) as ser:
            while True:
                raw = ser.readline().decode("utf-8", errors="ignore").strip()
                if not raw.startswith("{"):
                    continue

                try:
                    payload = json.loads(raw)
                except json.JSONDecodeError:
                    continue

                ts = datetime.now().strftime("%Y-%m-%d %H:%M:%S")
                event = payload.get("event", "UNKNOWN")
                details = payload.get("details", "")

                print(f"[{ts}] {event:<16} | {details}")
                with LOG_FILE.open("a", newline="", encoding="utf-8") as f:
                    csv.writer(f).writerow([ts, event, details])
    except serial.SerialException as e:
        print(f"\n[ERROR] Could not open {PORT}: {e}")
        print("Check that your board is plugged in, PORT matches Device Manager, and Arduino Serial Monitor is closed.")


if __name__ == "__main__":
    try:
        main()
    except KeyboardInterrupt:
        print("\nLogger stopped. Generating graph...")
        save_graph()