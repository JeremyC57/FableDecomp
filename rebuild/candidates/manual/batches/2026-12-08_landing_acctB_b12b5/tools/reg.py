P = "/opt/fable_lane/w22/b1208/00816410/tools/sched/"
src = open(P + "t11.py").read().replace("run()", "")
src = src.replace("Hook(0x107b4f22, on_cycle)\nHook(0x107b5244, on_pick)\nHook(0x107b4e25, on_region)", "")
exec(src)
def on_dag():
    if not state["fn"] or TARGET not in state["fn"]: return
    hdr = u32(0x108a8054); first = u32(hdr); last = u32(hdr + 4)
    nd = first; res = []; n = 0
    while nd and n < 300:
        res.append(nd)
        if nd == last: break
        nd = u32(nd); n += 1
    out["events"].append(["dag", [node(x) for x in res]])
Hook(0x107b4e16, on_dag)
run()
