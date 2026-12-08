# trkdiff.py <base.json> <after.json>: status moves between two naming_status --dump-rec dumps
import json,sys
def load(p):
    d=json.load(open(p))
    if isinstance(d,dict) and "records" in d: d=d["records"]
    if isinstance(d,dict): return {k:(v.get("status") if isinstance(v,dict) else v) for k,v in d.items()}
    return {r.get("address"):r.get("status") for r in d}
b=load(sys.argv[1]); a=load(sys.argv[2])
for k in sorted(set(b)|set(a)):
    if b.get(k)!=a.get(k): print(k,b.get(k),a.get(k),sep="\t")
