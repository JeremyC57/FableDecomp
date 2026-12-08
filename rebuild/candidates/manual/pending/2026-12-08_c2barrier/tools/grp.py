"""grp.py -- gdb side (run by grp_host.py): trace VC7.1 c2.dll's GROUP split-barrier pass 0x107A8F54 (>= 3 candidates, >= 100 blocks).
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

def on_split():
    if active[0]: nsplit[0] += 1; EV(["split", nsplit[0], setids(u32(reg("esp") + 8))])
def on_chosen():
    if not active[0]: return
    c = u32(reg("esp") + 0x20)
    EV(["chosen", u32(c + 0x1c), reg("ebx"), u32(c + 0xc)])
def preds(b):
    r = []; n = u32(b + 8); k = 0
    while n and k < 64:
        r.append(bo(u32(n + 8))); n = u32(n + 4); k += 1
    return r
def on_grp():
    if not active[0]: return
    esp = reg("esp")
    # block ordinals from the function's block list (arg1 +8 -> head -> blocks linked at +0), 1-based in layout order
    try:
        b = u32(u32(u32(esp + 4) + 8)); k = 0; lst = {}
        while b and k < 5000:
            k += 1; lst[b] = k; b = u32(b)
        if lst and not cfg.get("prio_order"):      # default: ordinals = position in the block list AT THIS CALL (layout order)
            same = all(order.get(x) == y for x, y in lst.items()) if order else None
            order.clear(); order.update(lst); EV(["order_from_list", len(lst), same])
    except Exception: EV(["err", traceback.format_exc()])
    EV(["grp", nsplit[0], setids(u32(esp + 8)), setids(u32(esp + 0xc)), u32(0x108817b8)])
def on_grp_regions():
    if not active[0]: return
    esp = reg("esp"); ids = set(setids(u32(esp + 0x2c))); blocks = []
    for b, o in sorted(order.items(), key=lambda x: x[1]):
        blocks.append([o, u32(b + 0x38), setids(u32(b + 0x54)), setids(u32(b + 0x40)), setids(u32(b + 0x44)),
                       sorted(ids & set(setids(u32(b + 0x48)))), sorted(ids & set(setids(u32(b + 0x4c)))), sorted(ids & set(setids(u32(b + 0x50)))),
                       preds(b), succs(b), rd(b + 0xa6, 1)[0], u32(b + 0x18)])
    recs = []; r = u32(esp + 0x18); k = 0
    while r and k < 400:
        recs.append(setids(u32(r + 4))); r = u32(r); k += 1
    EV(["regions", nsplit[0], u32(esp + 0x1c), recs, blocks, setids(u32(esp + 0x30))])
def gsite(name, r):
    def f():
        if active[0]: EV(["gbar", name, bo(reg(r))])
    return f
def on_inblk():
    if not active[0]: return
    esp = reg("esp"); c = u32(esp + 8)
    EV(["inblk", bo(u32(esp + 4)), u32(c + 0x1c), setids(u32(esp + 0xc))])
def on_inblk_bar():
    if not active[0]: return
    esp = reg("esp"); t = u32(esp + 0x10); r = rd(t, 0x18)
    EV(["inblk_bar", bo(reg("esi")), u32(u32(esp + 0x24) + 0x1c), struct.unpack_from("<I", r, 4)[0], struct.unpack_from("<H", r, 0x14)[0], setids(reg("ebx"))])
def on_sp_bar():
    if not active[0]: return
    EV(["splitpass_bar", nsplit[0], reg("eax"), bo(u32(reg("ebp") + 0xc))])
Hook(0x1077C08E, on_pipe); Hook(0x1078244D, on_blk); Hook(0x1078B2AA, on_split); Hook(0x107834A4, on_chosen)
Hook(0x107A8F54, on_grp); Hook(0x10740BB6, on_grp_regions)
Hook(0x1074099F, gsite("start:no_pred_in_region", "ebp")); Hook(0x10740DBC, gsite("pred_end:pred_in_other_region", "eax"))
Hook(0x10740CCE, gsite("end:no_succ_in_region", "ebp")); Hook(0x10740A4C, gsite("succ_start:succ_in_other_region", "eax"))
Hook(0x10740DE2, gsite("start+end:block_has_no_free_register", "ebp"))
Hook(0x10740EBC, on_inblk); Hook(0x107411CD, on_inblk_bar); Hook(0x1078BEA2, on_sp_bar)
curw = [0]
def on_walker1():
    if not active[0]: return
    esp = reg("esp"); c = u32(esp + 4); curw[0] = u32(c + 0x1c)
    EV(["walker", curw[0], nsplit[0], setids(u32(esp + 8)), bo(u32(c + 0x28)), bo(u32(c + 0x2c))])
def wsite(name, blkreg=None):
    def f():
        if not active[0]: return
        if blkreg: b = bo(reg(blkreg))
        else: b = bo(u32(reg("esp") + 0x24))
        EV(["wbar", name, curw[0], b])
    return f
Hook(0x107A9634, on_walker1)
Hook(0x107A9727, wsite("before_use:free_set_empty")); Hook(0x10730A51, wsite("at_flagged_tuple:free_set_empty"))
Hook(0x107A9672, wsite("block_end:free_set_empty")); Hook(0x1073FBE3, wsite("block_end:seed_succ_already_tagged", "ebp"))
Hook(0x107A9A72, wsite("block_end:succ_in_other_region", "ebx"))
def on_new_set():
    if not active[0]: return
    esp = reg("esp")
    EV(["new1c_set", nsplit[0], hex(u32(esp)), setids(u32(esp + 8)) if u32(esp + 8) else None, reg("eax")])
def on_new_one():
    if not active[0]: return
    EV(["new1c_one", nsplit[0], hex(u32(reg("esp"))), reg("eax")])
if cfg.get("creators"):
    Hook(0x107967B2, on_new_set); Hook(0x1078BD48, on_new_one)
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
