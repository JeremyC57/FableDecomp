#!/usr/bin/env python3
"""mkxr.py <tag> <objroot> <unitdir> <side: head|new> : witness501s `one`-shaped xr JSONs ($RV_A/work/<tag>/xr/<addr>.json) from objects
already compiled by vland (no compile): leaf = HEAD self (tracker base, TRKBASE) or the new // Leaf:, built = V.obj_text, pairs =
reloc_identity.check (as `one` does), vftables = witness501s.obj_vftables. Run from the repo root, lane env, RV_A set, python3 -I -B."""
import sys, os, json, glob, re
sys.path.insert(0, "/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/coordinator"); sys.path.insert(0, "/home/user/FableDecomp/tools/decomp_pipeline")
import witness501s as W, verify_and_land as V, reloc_identity as RI
tag, root, U, side = sys.argv[1:5]
base = json.load(open(os.environ["TRKBASE"]))
xd = W.wdir(tag) / "xr"; xd.mkdir(parents=True, exist_ok=True)
for a in [l.strip() for l in open(f"{U}/rows.txt") if l.strip()]:
    if side == "head": leaf = base[a]["self_leaf"]
    else: leaf = re.search(r"^//\s*Leaf:\s*(\S+)", open(f"{U}/rows/{a}.cpp").read(), re.M).group(1)
    obj = [p for p in glob.glob(f"{root}/**/{a}.obj", recursive=True)][0]
    retail = bytes.fromhex(W.cat()[a][3])
    built, sec, g = V.obj_text(obj, leaf)
    hard, warn, pairs = RI.check(str(W.R), V.OBJDUMP, obj, leaf, a, retail[:len(built)], built=built)
    (xd / (a + ".json")).write_text(json.dumps(dict(addr=a, status="RELOCATION_MATCH(obj)", leaf=leaf, extra=[], pairs=[[o, k, s, "%08x" % t] for o, k, s, t in pairs],
        hard=hard, unchecked=[w for w in warn if w.startswith("RELOC_UNCHECKED")], **W.slot_fields(W.obj_vftables(obj)))))
    print(a, side, leaf, len(pairs), "hard", len(hard))
