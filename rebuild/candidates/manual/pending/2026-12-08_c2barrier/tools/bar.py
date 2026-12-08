"""bar.py -- gdb side (run by c2dbg.probe through bar_host.py): trace VC7.1 c2.dll's split-barrier walker.
   0x107A9634 walker(cand, class register set)  -> per block 0x107A9518(cand, block, S, mode, class register set)
   Logs, for the function named in cfg["func"]: every walker call (candidate id, the sets), every 0x107A9518 call (block, mode,
   S in, block +0x40, result, S out), every barrier creation with its site, and -- for the candidate ids in cfg["watch"] --
   the state before every tuple (occupied set S1, free set S2, the tuple's operands).  Diagnostic only; nothing is patched."""
import json, os, struct, sys, traceback
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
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
def setids(hdr):
    ids = []
    try:
        ch = u32(hdr) if hdr else 0; m = 0
        while ch and m < 400:
            base, nxt, bits = struct.unpack("<3I", rd(ch, 12)); m += 1
            ids += [base + i for i in range(32) if bits >> i & 1]
            ch = nxt
    except Exception: ids.append("err")
    return ids
EV = out["events"].append
watch = set(cfg.get("watch", [87])); active = [False]; order = {}; detail = [False]; toggle = [None]; curid = [0]; nsplit = [-1]
class Hook(gdb.Breakpoint):
    def __init__(self, addr, fn, on=True):
        super().__init__(f"*{addr:#x}", internal=True); self.fn = fn; self.enabled = on
    def stop(self):
        try: return bool(self.fn())
        except Exception: EV(["err", traceback.format_exc()])
        return False
def on_pipe():
    fn = reg("eax")
    try: name = cstr(u32(u32(fn) + 4))
    except Exception: name = "?"
    active[0] = cfg.get("func", "InitialiseFromFileData") in (name or "")
    if active[0]: EV(["pipe", name])
def on_blk():
    if not active[0]: return
    b = reg("ebx")
    if b not in order: order[b] = len(order) + 1
def bo(b): return order.get(b, 0)
def succs(b):
    r = []; n = u32(b + 0xc); k = 0
    while n and k < 64:
        r.append(bo(u32(n + 0xc))); n = u32(n); k += 1
    return r
def opnds(lst):
    res = []; k = 0
    while lst and k < 12:
        k += 1
        try:
            o = rd(lst, 0x20); kind = o[8]; c = struct.unpack_from("<I", o, 0x1c)[0]; ent = [kind, o[0x14], o[0x15]]
            if kind == 1 and c:
                cr = rd(c, 0x20); t = cr[4]
                if t == 2:
                    d = struct.unpack_from("<I", cr, 0x10)[0]
                    ent += ["c", struct.unpack_from("<I", cr, 0x1c)[0], u32(d + 0x1c) if d else 0]
                elif t == 1:
                    ent += ["r", u32(struct.unpack_from("<I", cr, 8)[0] + 0x1c), rd(struct.unpack_from("<I", o, 0x18)[0] + 4, 1)[0]]
                else: ent += ["t%d" % t]
            elif kind == 0xb:
                ent += ["set", setids(struct.unpack_from("<I", o, 0x18)[0])]
            res.append(ent); lst = struct.unpack_from("<I", o, 0)[0]
        except Exception: res.append(["err"]); break
    return res
def on_walker():
    if not active[0]: return
    esp = reg("esp"); c = u32(esp + 4); cid = u32(c + 0x1c); curid[0] = cid
    stale = [[bo(b), u32(b + 0x38), u32(b + 0x3c)] for b in order if u32(b + 0x38) or u32(b + 0x3c)]
    EV(["walker", cid, nsplit[0], setids(u32(esp + 8)), setids(u32(0x108b0054)), setids(u32(0x108b0050)), setids(u32(c + 0x20)),
        bo(u32(c + 0x28)), bo(u32(c + 0x2c)), rd(c + 5, 2).hex(), stale])
    if cid in watch:
        blocks = []
        for b, o in sorted(order.items(), key=lambda x: x[1]):
            blocks.append([o, succs(b), setids(u32(b + 0x40)), int(cid in setids(u32(b + 0x48))), int(cid in setids(u32(b + 0x4c))),
                           int(cid in setids(u32(b + 0x50))), rd(b + 0xa6, 1)[0], setids(u32(b + 0x44)), setids(u32(b + 0x54))])
        EV(["blocks", cid, blocks])
        toggle[0] = True; return True
def on_walker_ret():
    if not active[0]: return
    EV(["walker_end", curid[0]])
    if detail[0]: toggle[0] = False; return True
calls = []
def on_t():
    if not active[0]: return
    esp = reg("esp"); c = u32(esp + 4); b = u32(esp + 8); s = u32(esp + 0xc)
    calls.append((u32(c + 0x1c), b, s))
    EV(["t", u32(c + 0x1c), bo(b), u32(esp + 0x10), setids(s), setids(u32(b + 0x40)), u32(b + 0x38), u32(b + 0x3c)])
def on_t_ret(val):
    def f():
        if not active[0] or not calls: return
        cid, b, s = calls.pop()
        EV(["t_ret", cid, bo(b), reg("eax") if val is None else val, setids(s)])
    return f
def site(name, blkreg=None, tupreg=None):
    def f():
        if not active[0]: return
        e = ["bar", name, curid[0]]
        if blkreg: e.append(bo(reg(blkreg)))
        elif calls: e.append(bo(calls[-1][1]))
        if tupreg:
            t = reg(tupreg); r = rd(t, 0x18); e += [struct.unpack_from("<I", r, 4)[0], r[8], struct.unpack_from("<H", r, 0x14)[0]]
        EV(e)
    return f
def on_tuple():
    if not active[0]: return
    t = reg("ebx"); r = rd(t, 0x30); esp = reg("esp")
    EV(["tu", struct.unpack_from("<I", r, 4)[0], r[8], r[9], struct.unpack_from("<H", r, 0x14)[0], r[0x16],
        setids(u32(esp + 0x10)), setids(reg("ebp")),
        opnds(struct.unpack_from("<I", r, 0x28)[0]), opnds(struct.unpack_from("<I", r, 0x2c)[0])])
def on_end():
    if not active[0]: return
    EV(["tend", setids(u32(reg("esp") + 0x10)), setids(reg("ebp"))])
def on_split():
    if active[0]: nsplit[0] += 1; EV(["split", nsplit[0], setids(u32(reg("esp") + 8))])
def on_chosen():
    if not active[0]: return
    c = u32(reg("esp") + 0x20)
    EV(["chosen", u32(c + 0x1c), reg("ebx"), u32(c + 0xc)])
def on_new():
    if not active[0]: return
    EV(["new1c", reg("eax"), u32(reg("esp")) ])
Hook(0x1077C08E, on_pipe); Hook(0x1078244D, on_blk); Hook(0x1078B2AA, on_split); Hook(0x107834A4, on_chosen)
Hook(0x107A9634, on_walker); Hook(0x107A9631, on_walker_ret)
Hook(0x107A9518, on_t); Hook(0x107A9472, on_t_ret(None)); Hook(0x107A9B17, on_t_ret(0))
Hook(0x107A9727, site("use_free_empty", tupreg="ebx")); Hook(0x10730A51, site("flagged_tuple_free_empty", tupreg="ebx"))
Hook(0x107A9672, site("block_end_free_empty")); Hook(0x1073FBE3, site("seed_succ_tagged", blkreg="ebp"))
Hook(0x107A9A72, site("succ_other_region", blkreg="ebx")); Hook(0x1078BD48, on_new)
det = [Hook(0x107A92A6, on_tuple, False), Hook(0x107A9404, on_end, False)]
exited = []
gdb.events.exited.connect(exited.append)
try:
    while not exited:
        try: gdb.execute("continue", to_string=True)
        except gdb.error:
            if exited or not inf.threads(): break
            raise
        if toggle[0] is not None:
            detail[0] = toggle[0]
            for h in det: h.enabled = toggle[0]
            toggle[0] = None
except Exception:
    out["error"] = traceback.format_exc()
fin()
