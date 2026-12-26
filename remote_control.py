import select
import sys
import termios
import time
import tty
import serial

DEFAULT_PORT = "/dev/rfcomm0"
BAUD = 115200
LINE_ENDING = b""      # Keep your verified setting
REPEAT_INTERVAL = 0.12
HOLD_TIMEOUT = 0.50

KEY_TO_CMD = {
    "w": "go",
    "s": "stop",
    "a": "turnleft",
    "d": "turnright",
}


def send_cmd(ser: serial.Serial, cmd: str) -> None:
    payload = cmd.encode("utf-8") + LINE_ENDING
    written = ser.write(payload)
    ser.flush()
    print(f"\r\nwrote {written}: {payload!r}", end="", flush=True)


def main() -> None:
    ser = serial.Serial(DEFAULT_PORT, BAUD, timeout=0.1)
    fd = sys.stdin.fileno()
    old_settings = termios.tcgetattr(fd)

    active_turn = None
    last_turn_time = 0.0
    last_repeat_send = 0.0

    print(f"Connected to {DEFAULT_PORT}. Keys: w=go, s=stop, a/d=hold turn, Esc=quit")
    try:
        tty.setcbreak(fd)
        while True:
            now = time.monotonic()
            rlist, _, _ = select.select([sys.stdin], [], [], 0.02)
            if rlist:
                ch = sys.stdin.read(1)
                if ch == "\x1b":  # Esc (note: arrow keys also start with \x1b)
                    break
                ch = ch.lower()
                if ch in KEY_TO_CMD:
                    cmd = KEY_TO_CMD[ch]
                    if ch in ("a", "d"):
                        if active_turn != ch or (now - last_repeat_send) >= REPEAT_INTERVAL:
                            send_cmd(ser, cmd)
                            last_repeat_send = now
                        active_turn = ch
                        last_turn_time = now
                    else:
                        active_turn = None
                        send_cmd(ser, cmd)

    finally:
        termios.tcsetattr(fd, termios.TCSADRAIN, old_settings)
        try:
            send_cmd(ser, "stop")
        finally:
            ser.close()


if __name__ == "__main__":
    main()
