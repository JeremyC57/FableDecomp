# gen2.py <batch dir>: generic (non-Alloc) rows. <batch>/cfg2.py defines ROWS = [dict(addr, module, name, length, src, test)];
# src/test are full texts. Writes src/<file>.cpp, test/<file>_test.cpp, rows.tsv, payload.json. The leaf is read from the src `// Leaf:` line.
import sys,os,json,re,importlib.util
bd=sys.argv[1]
spec=importlib.util.spec_from_file_location("cfg2",bd+"/cfg2.py"); cfg=importlib.util.module_from_spec(spec); spec.loader.exec_module(cfg)
os.makedirs(bd+"/src",exist_ok=True); os.makedirs(bd+"/test",exist_ok=True)
auth=[]; rows=[]
for r in cfg.ROWS:
    a=r["addr"].lower(); src=r["src"]; test=r["test"]
    leaf=re.search(r"^// Leaf: (\S+)",src,re.M).group(1)
    assert f"{a}_TEST PASS" in test, a
    fn=re.sub(r"[^A-Za-z0-9]","",r["module"])+"_"+re.sub(r"[^A-Za-z0-9]","",r["name"])+"_"+a
    open(f"{bd}/src/{fn}.cpp","w").write(src); open(f"{bd}/test/{fn}_test.cpp","w").write(test)
    e={"address":a,"module":r["module"],"name":r["name"],"source_cpp":src,"test_cpp":test,"pass_pattern":f"{a}_TEST PASS","leaf":leaf}
    if r.get("flags"): e["flags"]=r["flags"]
    auth.append(e); rows.append((a,r["module"],r["name"],r["length"]))
json.dump({"result":{"authored":auth}},open(bd+"/payload.json","w"),indent=1)
with open(bd+"/rows.tsv","w") as f:
    f.write("address\tmodule\tname\tlength\n")
    for x in rows: f.write("\t".join(map(str,x))+"\n")
print("wrote",len(rows),"rows")
