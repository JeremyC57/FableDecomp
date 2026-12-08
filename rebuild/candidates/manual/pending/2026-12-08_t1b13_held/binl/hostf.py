"""host.py <src.cpp> <out.json> [flags...]: compile under the c2 copy with binl.py (diagnostic, not a grade)."""
import sys, os, json
sys.path.insert(0, "/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad/w23/wt_T1B2/tools/decomp_pipeline/linux_lane/lane_tools/c2probe")
import c2dbg
src = sys.argv[1]; outp = sys.argv[2]; flags = sys.argv[3:]
tr, log, run = c2dbg.probe(src, os.path.join(os.path.dirname(os.path.abspath(__file__)), "binlf.py"), json.loads(os.environ.get("BINLF_CFG", "{}")), flags=flags, timeout=1500, obj_out=os.environ.get("OBJ_OUT"))
if tr is None or tr.get("error"):
    print("ERROR", log[-3000:] if log else "", (tr or {}).get("error")); sys.exit(1)
json.dump(tr["events"], open(outp, "w")); print("events", len(tr["events"]))
