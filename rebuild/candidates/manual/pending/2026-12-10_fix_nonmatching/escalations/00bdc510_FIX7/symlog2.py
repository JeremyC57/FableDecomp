# gdb script: kind-15 symbol allocations with candidate tuple lines from registers and the stack
exec(open("/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad/w23/agentFIX7/tools/sched/common.py").read())
out["k15"] = []
def on_alloc():
    if (reg("eax") & 0xff) != 15: return
    esp = reg("esp"); st = struct.unpack("<24I", rd(esp, 24 * 4))
    cand = []
    for r in ("ebx","esi","edi","ebp","ecx","edx"):
        v = reg(r)
        try: cand.append([r, v, u32(v + 4), u32(v + 0x14) & 0xffff])
        except Exception: cand.append([r, v, None, None])
    sc = []
    for i, v in enumerate(st):
        try: sc.append([i, v, u32(v + 4), u32(v + 0x14) & 0xffff])
        except Exception: pass
    out["k15"].append([len(out["events"]), cand, sc])
Hook(0x1075a0c5, on_alloc)
run()
