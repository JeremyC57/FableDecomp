# r2row.py <Class> [extra macros...]: autocfg -> mkovr (missing members) -> print a cfg R(...) line
import sys,os,subprocess,re,csv
S=os.environ["S"]; A=S+"/w23/agentDEF4"
c=sys.argv[1]; extra=sys.argv[2:]
pool={r["class"].split("::")[-1]:r for r in csv.DictReader(open("/home/user/FableDecomp/rebuild/candidates/manual/pending/2026-12-06_alloc_factories/POOL_DEF.tsv"),delimiter="\t")}
o=subprocess.run(["python3",A+"/gen/autocfg.py",c],capture_output=True,text=True).stdout
req=re.search(r"^REQ ?(.*)$",o,re.M).group(1).split(); miss=[m for m in re.search(r"^MISSING ?(.*)$",o,re.M).group(1).split(",") if m]
if any(m.endswith("?") for m in miss) or "NOTE" in o: print("#MANUAL",c,o.replace("\n"," | ")); sys.exit(0)
new=[]
if miss:
    r=subprocess.run(["python3",A+"/gen/mkovr.py",c,",".join(miss)],capture_output=True,text=True)
    new=[l for l in r.stdout.split("\n") if l.startswith("FABLE_RETAIL_")]
    if r.returncode or len(new)==0: print("#FAIL",c,r.stdout.replace("\n"," "),r.stderr.replace("\n"," ")); sys.exit(0)
macs=[m for m in req+new+extra if m!="FABLE_RETAIL_DEF_CLASS_BASE"]
ep="EP"
print(f' dict(addr="{pool[c]["address"]}", ctorpdb=PDB("{c}"), defines=[CS,DT,DB]+{macs!r}, includes=[FS,"engine/{c}.h"]),  # missing={",".join(miss) or "-"}')
