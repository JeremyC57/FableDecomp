"""df_host.py <src.cpp> <out.json> [flags...] : run df.py under the c2 copy (diagnostic)."""
import sys, os, json
sys.path.insert(0, "/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/c2probe")
import c2dbg
src = sys.argv[1]; outp = sys.argv[2]; flags = sys.argv[3:]
cfgx = json.loads(os.environ.get("DF_CFG", "{}"))
tr, log, run = c2dbg.probe(src, os.path.join(os.path.dirname(os.path.abspath(__file__)), "df.py"), cfgx, flags=flags, timeout=1500, obj_out=os.environ.get("OBJ_OUT"))
if tr is None or tr.get("error"):
    print("ERROR", log[-2000:] if log else "", (tr or {}).get("error")); sys.exit(1)
json.dump(tr["events"], open(outp, "w"))
import collections
print(collections.Counter(e[0] for e in tr["events"]))
