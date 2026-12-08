# mkrun_payload.py <run>: <run>_work/new/payload.json = head/payload.json with rows/<a>.cpp, tests/<a>_test.cpp (if any) and the new leaf
import json,sys,os,re
run=sys.argv[1].rstrip("/"); wk=os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(run))),"runwork",os.path.basename(run)+"_work","new"); os.makedirs(wk,exist_ok=True)
d=json.load(open(run+"/head/payload.json"))
for e in d["result"]["authored"]:
    a=e["address"]; src=open(f"{run}/rows/{a}.cpp").read(); e["source_cpp"]=src
    t=f"{run}/tests/{a}_test.cpp"
    if os.path.exists(t):
        e["test_cpp"]=open(t).read()
        pm=re.search(r"^// Pass: (.+)$",e["test_cpp"],re.M)   # DEF55: a new test names its own pass pattern
        if pm: e["pass_pattern"]=pm.group(1).strip()
    m=re.search(r"^// Leaf: (\S+)",src,re.M)
    if m: e["leaf"]=m.group(1)
    fm=re.search(r"^// Flags: (.+)$",src,re.M)
    if fm:
        fl=[f for f in fm.group(1).split() if f not in ("/O2","/Oy","/W3","none")]
        if fl: e["flags"]=fl
        else: e.pop("flags",None)
json.dump(d,open(wk+"/payload.json","w"),indent=1); print("wrote",wk+"/payload.json",[e["leaf"] for e in d["result"]["authored"]])
