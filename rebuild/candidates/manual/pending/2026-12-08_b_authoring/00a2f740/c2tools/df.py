"""df.py -- gdb side: dump the split-region dataflow sets (c2.dll 0x1078B51C) per block for one function. Diagnostic only."""
import json, os, struct, sys, traceback
sys.path.insert(0, "/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/c2probe")
import gdb
import c2dbg
cfg = json.load(open(os.environ["C2PRIO_CONFIG"]))
out = {"events": [], "error": None}
def fin(): json.dump(out, open(cfg["out"], "w"))
try:
    _g, inf, cfg = c2dbg.gdb_setup()
except Exception:
    out["error"] = traceback.format_exc(); fin(); raise SystemExit
def rd(a, n): return bytes(inf.read_memory(a, n))
def u32(a): return struct.unpack("<I", rd(a, 4))[0]
def reg(n): return int(gdb.selected_frame().read_register(n)) & 0xFFFFFFFF
def cstr(a):
    if not a: return None
    for size in (256, 64, 16, 4):
        try: return rd(a, size).split(b"\0")[0].decode("latin1")
        except gdb.MemoryError: continue
class Hook(gdb.Breakpoint):
    def __init__(self, addr, fn):
        super().__init__(f"*{addr:#x}", internal=True); self.fn = fn
    def stop(self):
        try: self.fn()
        except Exception: out["events"].append(["err", traceback.format_exc()])
        return False
active = [False]; order = {}
def on_pipe():
    fn = reg("eax")
    try: name = cstr(u32(u32(fn) + 4))
    except Exception: name = "?"
    active[0] = cfg.get("func", "InitialiseFromFileData") in (name or "")
    out["events"].append(["pipe", name])
def on_blk():
    if not active[0]: return
    b = reg("ebx")
    if b not in order:
        order[b] = len(order) + 1
        out["events"].append(["blk", b, order[b], rd(b + 0xa6, 1)[0]])
def walk(lst):
    res = []; n = 0
    while lst and n < 5000:
        b = u32(lst + 8); res.append(b); lst = u32(lst); n += 1
    return res
nsplit = [0]
def setids(hdr):
    ids = []
    try:
        ch = u32(hdr) if hdr else 0; m = 0
        while ch and m < 400:
            base, nxt, bits = struct.unpack("<3I", rd(ch, 12)); m += 1
            ids += [base + i for i in range(32) if bits >> i & 1]
            ch = nxt
    except Exception: pass
    return ids
def candreg(i):
    try:
        c = u32(0x108807b8 + 4 * (i & 0x3ff)); n = 0
        while c and n < 50:
            if u32(c + 0x1c) == i:
                d = u32(c + 0x10)
                return (u32(d + 0x1c) if d else 0), rd(c + 5, 1)[0]
            c = u32(c + 0x30); n += 1
    except Exception: pass
    return None, None
def on_df():
    if not active[0]: return
    nsplit[0] += 1
    if nsplit[0] == cfg.get("dumpsplit", 8):
        esp0 = reg("esp"); rows0 = []
        for b in walk(u32(esp0 + 4)):
            r = [order.get(b, 0)]
            for off in (0x40, 0x44, 0x48, 0x50, 0x54):
                ids = setids(u32(b + off)); lst = []
                for i in ids:
                    rg, f5 = candreg(i)
                    if rg: lst.append([i, rg])
                r.append([len(ids), lst])
            rows0.append(r)
        out["events"].append(["livesets", rows0])
    esp = reg("esp"); l1 = u32(esp + 4); flag = u32(esp + 0xc)
    rows = []
    for b in walk(l1):
        rows.append([order.get(b, 0)] + list(struct.unpack("<7I", rd(b + 0x24, 0x1c))))
    out["events"].append(["df_in", u32(esp), flag, rows])
    kt = []
    for b in walk(l1):
        t = u32(b + 0x20); first = u32(b + 0x1c); n = 0; pos = 0
        while t and t != first and n < 20000:
            n += 1; pos += 1
            raw = rd(t, 0x30)
            if raw[8] == 0x1c:
                ids = []; l = struct.unpack_from("<I", raw, 0x1c)[0]; m = 0
                while l and m < 500:
                    c = u32(l + 4); ids.append(u32(c + 0x1c)); l = u32(l); m += 1
                def tinfo(q):
                    try:
                        r2 = rd(q, 0x30); res = [r2[8], struct.unpack_from("<H", r2, 0x14)[0], r2[9]]
                        for off in (0x2c, 0x28):
                            ops = []; o = struct.unpack_from("<I", r2, off)[0]; k = 0
                            while o and k < 8:
                                k += 1
                                try:
                                    orr = rd(o, 0x20); kind = orr[8]; cl = struct.unpack_from("<I", orr, 0x1c)[0]
                                    cid = None
                                    if kind == 1 and cl and cl != 0x108a92e4:
                                        cr = rd(cl, 0x20)
                                        if cr[4] == 2: cid = struct.unpack_from("<I", cr, 0x1c)[0]
                                    ops.append([kind, cid])
                                    o = struct.unpack_from("<I", orr, 0)[0]
                                except Exception: break
                            res.append(ops)
                        return res, struct.unpack_from("<I", r2, 0x10)[0], struct.unpack_from("<I", r2, 0)[0]
                    except Exception: return None, 0, 0
                ctx = []
                q = struct.unpack_from("<I", raw, 0x10)[0]
                for _ in range(4):
                    inf_, q, _n = tinfo(q); ctx.append(inf_)
                    if not q: break
                ctx2 = []
                q = struct.unpack_from("<I", raw, 0)[0]
                for _ in range(3):
                    inf_, _p, q = tinfo(q); ctx2.append(inf_)
                    if not q: break
                out["events"].append(["ktctx", order.get(b, 0), pos, ctx, ctx2])
                kt.append([order.get(b, 0), pos, struct.unpack_from("<H", raw, 0x14)[0], raw[0x16], struct.unpack_from("<I", raw, 0x20)[0], ids, raw.hex()])
            t = struct.unpack_from("<I", raw, 0x10)[0]
    out["events"].append(["kt", kt])
def on_dfx():
    if not active[0]: return
    esp = reg("esp"); l1 = u32(esp + 0x14)
    rows = []
    for b in walk(l1):
        rows.append([order.get(b, 0)] + list(struct.unpack("<2I", rd(b + 0x24, 8))))
    out["events"].append(["df_out", rows])
def on_piece(parent_reg):
    def f():
        if not active[0]: return
        new = reg("eax"); par = reg(parent_reg)
        out["events"].append(["piece", u32(new + 0x1c), u32(par + 0x1c)])
    return f
nsplit_seen = [-1]
def on_split():
    if active[0]: nsplit_seen[0] += 1
    if active[0]:
        out["events"].append(["split"])
seen_kt = set()
def scan_kt(tag):
    new = []
    for b, o in list(order.items()):
        t = u32(b + 0x20); first = u32(b + 0x1c); n = 0; pos = 0
        while t and t != first and n < 20000:
            n += 1; pos += 1
            raw = rd(t, 0x24)
            if raw[8] == 0x1c and t not in seen_kt:
                seen_kt.add(t)
                ids = []
                try:
                    hdr = struct.unpack_from("<I", raw, 0x18)[0]
                    ch = u32(hdr) if hdr else 0; m = 0
                    while ch and m < 200:
                        base, nxt, bits = struct.unpack("<3I", rd(ch, 12)); m += 1
                        ids += [base + i for i in range(32) if bits >> i & 1]
                        ch = nxt
                except Exception as ex: ids = ["err"]
                # neighbours
                nb = []
                p = struct.unpack_from("<I", raw, 0x10)[0]
                for q in (p, struct.unpack_from("<I", raw, 0)[0]):
                    try:
                        r2 = rd(q, 0x18); nb.append([r2[8], struct.unpack_from("<H", r2, 0x14)[0]])
                    except Exception: nb.append(None)
                new.append([o, pos, struct.unpack_from("<H", raw, 0x14)[0], ids, nb])
            t = struct.unpack_from("<I", raw, 0x10)[0]
    if new: out["events"].append(["newkt", tag, new])
def on_chosen():
    if not active[0]: return
    c = u32(reg("esp") + 0x20)
    out["events"].append(["chosen", u32(c + 0x1c), reg("ebx")])
def on_ktraw():
    if not active[0]: return
    t = reg("ebx"); b = reg("esi")
    raw = rd(t, 0x24)
    if raw[0x16]: return
    if cfg.get("wi_split") is not None and nsplit_seen[0] == cfg["wi_split"] and 0 < order.get(b, 0) < cfg.get("wi_below", 134) and order.get(b, 0) not in cfg.get("wi_keep", []):
        hdr0 = struct.unpack_from("<I", raw, 0x18)[0]
        if hdr0:
            inf.write_memory(hdr0, struct.pack("<I", 0))
            out["events"].append(["wi", order.get(b, 0)])
        return
    ids = []
    hdr = struct.unpack_from("<I", raw, 0x18)[0]
    ch = u32(hdr) if hdr else 0; m = 0
    while ch and m < 400:
        base, nxt, bits = struct.unpack("<3I", rd(ch, 12)); m += 1
        ids += [base + i for i in range(32) if bits >> i & 1]
        ch = nxt
    # position from block end, and the previous tuples' opcodes
    pos = 0; q = u32(b + 0x20); first = u32(b + 0x1c)
    while q and q != t and q != first and pos < 5000:
        pos += 1; q = u32(q + 0x10)
    out["events"].append(["ktraw", order.get(b, 0), pos, struct.unpack_from("<H", raw, 0x14)[0], sorted(ids)])
Hook(0x1078b17e, on_ktraw)
Hook(0x1077C08E, on_pipe); Hook(0x1078244D, on_blk); Hook(0x1078B51C, on_df); Hook(0x1078B625, on_dfx)
Hook(0x1078B499, on_piece("esi")); Hook(0x1078BF4B, on_piece("ebp")); Hook(0x1078B2AA, on_split); Hook(0x107834A4, on_chosen)
exited = []
gdb.events.exited.connect(exited.append)
try:
    while not exited:
        try: gdb.execute("continue", to_string=True)
        except gdb.error:
            if exited or not inf.threads(): break
            raise
except Exception:
    out["error"] = traceback.format_exc()
fin()
