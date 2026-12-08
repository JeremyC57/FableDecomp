# handback2.py <bN>: VERDICTS.tsv + HEADERS_TOUCHED.txt for a generic (cfg2) batch, from vland.log, OBJCHECK.tsv and the overlay opt-ins
import sys,os,re,glob,json,subprocess
S=os.environ["S"]; A=S+"/w23/agentDEF4"; W=S+"/w23/wt_DEF4"; T=W+"/tools/decomp_pipeline/linux_lane/lane_tools"
b=sys.argv[1]; bd=f"{A}/batches/{b}"
mine={}
for h in glob.glob(f"{A}/HEADERS/**/*.h",recursive=True):
    rel=os.path.relpath(h,f"{A}/HEADERS"); t=open(h,errors="replace").read()
    for m in re.finditer(r"#ifdef (FABLE_RETAIL_\w+)\n\s*// Opt-in \((?:agent DEF|pilot)",t): mine[m.group(1)]=rel
grade={}
for l in open(bd+"/vland.log"):
    m=re.match(r"([0-9a-f]{8})\s+(MATCH|RELOCATION_MATCH|DIFFER\S*|LEAF\S*|SRC_FAIL|HEADER_POLICY)\s+(\S+)",l)
    if m: grade[m.group(1)]=(m.group(2),m.group(3))
oc={l.split("\t")[0]:l.rstrip("\n") for l in open(bd+"/OBJCHECK.tsv")} if os.path.exists(bd+"/OBJCHECK.tsv") else {}
hc=subprocess.run(["python3",f"{T}/coordinator/hdrcheck2.py",f"{A}/HEADERS"],cwd=W,capture_output=True,text=True,env=dict(os.environ,HDRCHECK_STUBS=A+"/stubinc")).stdout
hcl={l.split()[1]:l for l in hc.splitlines() if l.startswith(("CHANGED","NEW"))}
touched=set(); held=json.load(open(bd+"/HELD.json")) if os.path.exists(bd+"/HELD.json") else {}
with open(bd+"/VERDICTS.tsv","w") as f:
    f.write("address\tleaf\tverdict\treason_or_blocker\theaders_touched\n")
    for x in json.load(open(bd+"/payload.json"))["result"]["authored"]:
        a=x["address"]; g=grade.get(a,("NOT_GRADED","-")); src=x["source_cpp"]
        used=[d for d in re.findall(r"#define (FABLE_RETAIL_\w+)",src) if d in mine]
        hs=sorted({mine[d] for d in used}); touched.update(hs)
        ok=g[0] in("RELOCATION_MATCH","MATCH") and g[1]=="PASS"
        v=g[0] if ok else "HELD"
        o=oc.get(a,"").split("\t")
        reason=(f"strict headers + strict leaf, test PASS; my opt-ins: {', '.join(used) or 'none'}; objcheck2 {o[2] if len(o)>2 else '-'}" if ok else f"grade {g[0]} test {g[1]}"+(f"; {held[a]}" if a in held else ""))
        f.write(f"{a}\t{x['leaf']}\t{v}\t{reason}\t{','.join(hs) or '-'}\n")
for a,r in held.items():
    pass
with open(bd+"/HEADERS_TOUCHED.txt","w") as f:
    for h in sorted(touched): f.write(f"{h}\n    {hcl.get(h,'(no hdrcheck2 line)')}\n")
print(open(bd+"/VERDICTS.tsv").read()); print(open(bd+"/HEADERS_TOUCHED.txt").read())
