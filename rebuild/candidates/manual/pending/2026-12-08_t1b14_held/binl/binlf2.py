"""binlf2.py (T1B14: + per-site ordinals cfg["idx"]) -- binl.py + FORCE: at 0x1078CFCA (`test esi,esi ; je budget`) set esi=0 for cfg["force"] callees inside cfg["func"] (diagnostic oracle only).
 gdb side: log c2.dll 13.10.3077 inline decisions on BOTH paths (budget 0x107284A3 and heuristic 0x1078D1AA).
Budget: accept iff callee IL size (sym+0x6D) <= 40 or share ([esp+0x20]) >= size; global cap 0x10882b5c > 0x88b8 rejects."""
import json, os, struct, sys, traceback
sys.path.insert(0, "/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad/w23/wt_T1B2/tools/decomp_pipeline/linux_lane/lane_tools/c2probe")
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
cur = {}
def nm():
    try: return cstr(u32(reg("ebx") + 4))
    except Exception: return "?"
def on_entry():        # 0x1078cfa2 (both paths join here; ebx = callee sym)
    global cur
    cur = {"n": nm(), "p": "?"}
def on_bud():          # 0x107284a3 budget path
    cur["p"] = "B"; cur["cap"] = u32(0x10882b5c)
def on_bsz():          # 0x107284ba: ecx size, edx share
    cur["sz"] = reg("ecx"); cur["sh"] = struct.unpack("<i", struct.pack("<I", reg("edx")))[0]
def on_heu():          # 0x1078cfd5 heuristic call
    cur["p"] = "H"
def on_acc():          # 0x1078d601 accept
    cur["r"] = 1; out["events"].append(["d", dict(cur)])
def on_rej():          # 0x107284cc reject (budget) / 0x1078cfe2 reject (heuristic)
    cur["r"] = 0; out["events"].append(["d", dict(cur)])
PIPE = {"n": ""}
CNT = {}
IDX = {k: set(v) for k, v in cfg.get("idx", {}).items()}   # per force-prefix: global ordinals (0-based, over the whole TU) to force
def on_force():       # 0x1078cfca: esi == 0 -> budget path
    n = nm() or ""
    for f in cfg.get("force", []):
        if n.startswith(f):
            k = CNT.get(f, 0); CNT[f] = k + 1; cur["ord"] = k
            if cfg.get("func", "") in (PIPE["n"] or "") and (f not in IDX or k in IDX[f]):
                gdb.execute("set $esi = 0"); cur["forced"] = 1
            break
def on_pipe():
    fn = reg("eax")
    try: name = cstr(u32(u32(fn) + 4))
    except Exception: name = "?"
    PIPE["n"] = name or ""; out["events"].append(["pipe", name])
for a, f in ((0x1078cfa2, on_entry), (0x107284a3, on_bud), (0x107284ba, on_bsz), (0x1078cfd5, on_heu),
             (0x1078d601, on_acc), (0x107284cc, on_rej), (0x1078cfe2, on_rej), (0x1077C08E, on_pipe), (0x1078cfca, on_force)):
    Hook(a, f)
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
