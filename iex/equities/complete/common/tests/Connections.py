#!/usr/bin/env python3
# Integration test: bring the exchange up (--serve) and verify every connection.
import socket, struct, subprocess, sys, time, os

BINARY = os.environ.get("IEX_SIMULATOR", "./build/iex_simulator")
ORDER_ENTRY = ("127.0.0.1", 9111)
# (name, group, port, expected_to_publish)
FEEDS = [
    ("Tops", "233.54.12.11", 10101, True),
    ("Deep", "233.54.12.12", 10102, True),
    ("DeepPlus", "233.54.12.13", 10103, True),
]

failures = []

def check(name, ok, detail=""):
    print(f"  [{'PASS' if ok else 'FAIL'}] {name} {detail}")
    if not ok:
        failures.append(name)

# Bring the exchange up in serve mode.
proc = subprocess.Popen([BINARY, "--serve"], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
time.sleep(1.5)

try:
    # 1) Market data: join each feed's multicast group and receive at least one segment.
    for name, group, port, expected in FEEDS:
        s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM, socket.IPPROTO_UDP)
        s.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
        s.bind(("", port))
        mreq = struct.pack("4sl", socket.inet_aton(group), socket.INADDR_ANY)
        s.setsockopt(socket.IPPROTO_IP, socket.IP_ADD_MEMBERSHIP, mreq)
        s.settimeout(3)
        try:
            data, _ = s.recvfrom(2048)
            check(f"multicast {name} ({group}:{port})", len(data) >= 40, f"{len(data)} bytes")
        except socket.timeout:
            if expected:
                check(f"multicast {name} ({group}:{port})", False, "no datagrams")
            else:
                print(f"  [SKIP] multicast {name} ({group}:{port}) — no publisher wired")
        finally:
            s.close()

    # 2) Order entry: connect and submit a FIX NewOrderSingle (framed 8=/9=/35=D/.../10=).
    try:
        c = socket.create_connection(ORDER_ENTRY, timeout=3)
        body = b"35=D\x0134=1\x0111=999\x0138=100\x0140=2\x0144=10000\x0154=1\x01"
        head = b"8=FIXT.1.1\x019=" + str(len(body)).encode() + b"\x01"
        checksum = sum(head + body) % 256
        msg = head + body + b"10=%03d\x01" % checksum
        c.sendall(msg)
        check("order-entry connect + NewOrderSingle", True, f"{ORDER_ENTRY[0]}:{ORDER_ENTRY[1]}")
        c.close()
    except OSError as error:
        check("order-entry connect + NewOrderSingle", False, str(error))

finally:
    proc.terminate()
    try:
        proc.wait(timeout=5)
    except subprocess.TimeoutExpired:
        proc.kill()

print()
if failures:
    print(f"FAILED: {len(failures)} connection test(s): {', '.join(failures)}")
    sys.exit(1)
print("All connection tests passed.")