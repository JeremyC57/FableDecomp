"""bar_host.py <src.cpp> <out.json> [flags...] : run phook.py under a COPY of c2.dll (c2dbg.probe; diagnostic).
   env PH_CFG='{"func": "...", "watch": [87]}'  OBJ_OUT=<path> keeps the object."""
import sys, os, json, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import c2dbg
src = sys.argv[1]; outp = sys.argv[2]; flags = sys.argv[3:]
cfgx = json.loads(os.environ.get("PH_CFG", "{}"))
tr, log, run = c2dbg.probe(src, os.path.join(os.path.dirname(os.path.abspath(__file__)), "phook.py"), cfgx, flags=flags, timeout=1500, obj_out=os.environ.get("OBJ_OUT"))
if tr is None or tr.get("error"):
    print("ERROR", log[-2000:] if log else "", (tr or {}).get("error")); sys.exit(1)
json.dump(tr["events"], open(outp, "w"))
print(collections.Counter(e[0] for e in tr["events"]))
