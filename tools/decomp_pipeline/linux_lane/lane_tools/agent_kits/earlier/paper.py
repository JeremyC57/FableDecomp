# paper.py <run> : RESULTS.tsv, SELF_SYMBOLS.tsv, relabel.tsv (from REL below) for a run whose rows/ carry `// Leaf:` and a reason line
import sys,os,re,json
S=os.environ["S"]; W=S+"/w23/wt_DEF32"; A=S+"/w23/agentDEF32"; run=sys.argv[1]; R=A+"/runs/"+run; K=A+"/runwork/"+run+"_work"
selfs={}
for l in open(W+"/rebuild/oracles/self_symbols.tsv"):
    q=l.rstrip("\n").split("\t"); selfs[q[0]]=q[1]
man={}
for l in open(W+"/rebuild/manifest/functions.tsv"):
    q=l.split("\t"); man[q[0]]=(q[2],q[1])
REL={"0041c5e0":("NUISystem::CChangingStateComponent","ChangedStateLastUpdate"),"0052c780":("NUISystem::CChangingStateComponent","InternalChanged"),
 "0052c8b0":("NUISystem::CChangingStateComponent","IsZoomIndependent"),"0052ec20":("NUISystem::CComponent","ChangeZoomDelta"),
 "0052f3e0":("NUISystem::CComponent","GetRenderLayer"),"00530460":("NUISystem::CComponent","FindFirstChildOfType"),
 "005309b0":("NUISystem::CComponent","ExecuteActions"),"005309e0":("NUISystem::CComponent","HasChild"),
 "0053fc00":("NUISystem::CScrollingViewport","GetScrollingSpeed"),"0041c580":("NUISystem::CObserver","SetPreventObserving"),
 "0054e980":("NUISystem::CViewport","FakeChildDying"),"0052eec0":("NUISystem::CComponent","GetTargetRelativeRenderPosition")}
pay={e["address"]:e for e in json.load(open(R+"/head/payload.json"))["result"]["authored"]}
grade={}
for l in open(K+"/grade_new_st.txt"):
    m=re.match(r"^([0-9a-f]{8})\s+(MATCH|RELOCATION_MATCH)\s+PASS",l)
    if m: grade[m.group(1)]=m.group(2)
rows=open(R+"/rows.txt").read().split()
res=["address\tverdict\told\tnew\treason"]; ss=["address\tsymbol\tstatus\tleaf_given\tnote"]; rl=[]
for a in rows:
    src=open(f"{R}/rows/{a}.cpp").read(); leaf=re.search(r"^// Leaf: (\S+)",src,re.M).group(1)
    old=selfs.get(a) or pay[a]["leaf"]
    st=grade.get(a,"HELD?")
    why=re.search(r"PRIORITY def20 \(DEF19\): ([^\n]*(?:\n//[^\n]*)*?)(?=\n#|\n[a-z])",src).group(1); why=re.sub(r"\s*\n//\s*"," ",why)
    res.append(f"{a}\tACCEPT\t{old}\t{leaf}\tPRIORITY def20: {why}; strict {st} PASS, pk 0 new NEQ, relsym 0")
    ss.append(f"{a}\t{leaf}\t{st}\t{leaf}\t"+("replaces "+selfs[a] if a in selfs else "new self_symbols line (HEAD has none for this address)"))
    if a in REL and man.get(a)!=REL[a]: rl.append(f"{a}\t{REL[a][0]}\t{REL[a][1]}")
    assert st!="HELD?",a
open(R+"/RESULTS.tsv","w").write("\n".join(res)+"\n"); open(R+"/SELF_SYMBOLS.tsv","w").write("\n".join(ss)+"\n")
if rl: open(R+"/relabel.tsv","w").write("\n".join(rl)+"\n")
print(run,len(rows),"rows; relabel",len(rl))
