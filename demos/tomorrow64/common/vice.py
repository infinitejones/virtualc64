"""Headless VICE driver over the binary monitor: run a program, move the joystick, grab real frames."""
import socket, struct, subprocess, time, os, numpy as np
from PIL import Image
PAL = [0x000000,0xFFFFFF,0x813338,0x75CEC8,0x8E3C97,0x56AC4D,0x2E2C9B,0xEDF171,0x8E5029,0x553800,0xC46C71,0x4A4A4A,0x7B7B7B,0xA9FF9F,0x706DEB,0xB2B2B2]
PAL = np.array([[c>>16, c>>8&255, c&255] for c in PAL], np.uint8)
class Vice:
    def __init__(s, args, port=6502, warp=True):
        s.port = port
        s.p = subprocess.Popen(["xvfb-run", "-a", "x64sc", "-default", "-pal", "-sounddev", "dummy", "-controlport1device", "37", "-controlport2device", "37", "-binarymonitor",
            "-binarymonitoraddress", f"ip4://127.0.0.1:{port}"] + (["-warp"] if warp else []) + args,
            stdout=open(f"/tmp/vice{port}.log", "w"), stderr=subprocess.STDOUT, start_new_session=True)
        for _ in range(100):
            try: s.s = socket.create_connection(("127.0.0.1", port)); break
            except OSError: time.sleep(0.1)
        s.id = 0; s.buf = b""; s.stopped = False; s.joy(0, 0); s.joy(0, 1); s.go()
    def _recv(s, n):
        while len(s.buf) < n:
            d = s.s.recv(65536)
            if not d: raise EOFError
            s.buf += d
        r, s.buf = s.buf[:n], s.buf[n:]; return r
    def msg(s):
        h = s._recv(12); ln = struct.unpack("<I", h[2:6])[0]
        return h[6], h[7], struct.unpack("<I", h[8:12])[0], s._recv(ln)
    def cmd(s, c, body=b""):
        s.id += 1
        s.s.sendall(b"\x02\x02" + struct.pack("<II", len(body), s.id) + bytes([c]) + body)
        while True:
            t, e, i, b = s.msg()
            if t == 0x62: s.stopped = True
            if t == 0x63: s.stopped = False
            if i == s.id:
                if e: raise RuntimeError(f"cmd {c:x} error {e:x}")
                return b
    def go(s): s.cmd(0xAA)
    def mem(s, a, b, space=0): return s.cmd(0x01, struct.pack("<BHHBH", 0, a, b, space, 0))[2:]
    def poke(s, a, data, space=0): s.cmd(0x02, struct.pack("<BHHBH", 0, a, a+len(data)-1, space, 0) + bytes(data))
    def joy(s, v, port=1):
        """bits up/down/left/right/fire = 1/2/4/8/16; port 1 is the C64's port 2, port 0 its port 1"""
        s.cmd(0xA2, struct.pack("<HH", port, v ^ 0x1f))
    def clock(s):
        b = s.cmd(0x31, b"\x00"); n = struct.unpack("<H", b[:2])[0]; o = 2; r = {}
        for _ in range(n): r[b[o+1]] = struct.unpack("<H", b[o+2:o+4])[0]; o += b[o]+1
        return r
    def until(s, addr, times=1, space=0):
        """run until PC hits addr; returns C64 cycle stamp"""
        b = s.cmd(0x12, struct.pack("<HHBBBBB", addr, addr, 1, 1, 4, 0, space)); num = struct.unpack("<I", b[:4])[0]
        for _ in range(times):
            s.stopped = False; s.go()
            while not s.stopped:
                t, e, i, b = s.msg()
                if t == 0x62: s.stopped = True
        s.cmd(0x13, struct.pack("<I", num))
    def frames(s, n, line_addr=None):
        """let emulated time pass: n PAL frames counted through the KERNAL-free CIA-less VICE clock"""
        t0 = s.cyc()
        while s.cyc() - t0 < n * 19656:
            s.go(); time.sleep(0.004)
    def cyc(s):
        b = s.cmd(0x31, b"\x00"); n = struct.unpack("<H", b[:2])[0]; o = 2; r = {}
        for _ in range(n): r[b[o+1]] = struct.unpack("<H", b[o+2:o+4])[0]; o += b[o]+1
        lin, cy = r.get(0x35, 0), r.get(0x36, 0)
        return lin*63+cy
    def shot(s, name=None, scale=2):
        b = s.cmd(0x84, b"\x01\x00")
        ln, dw, dh, ox, oy, iw, ih, bpp = struct.unpack("<IHHHHHHB", b[:17])
        px = np.frombuffer(b[ln+4:], np.uint8)[:dw*dh].reshape(dh, dw)
        im = Image.fromarray(PAL[px & 15]); s.geom = (dw, dh, ox, oy, iw, ih)
        if name: im.resize((im.width*scale, im.height*scale), 0).save(name)
        return im
    def close(s):
        try: s.cmd(0xBB)
        except Exception: pass
        time.sleep(.2)
        try: os.killpg(s.p.pid, 15)
        except OSError: pass
def regs(v, sp=0):
    b = v.cmd(0x31, bytes([sp])); n = b[0] | b[1] << 8; o = 2; d = {}
    for _ in range(n): d[b[o+1]] = b[o+2] | b[o+3] << 8; o += b[o]+1
    return d
