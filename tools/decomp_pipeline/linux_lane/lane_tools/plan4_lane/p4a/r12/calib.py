# calib.py : R11c calibration (no build). For every slot family (the class that introduces slot N at col_offset 0, and every class
# whose RTTI hierarchy holds it at offset 0 with a col-0 vftable), compare every agree_pdb body at slot N: method name, parameters,
# `this` qualifier and return type (llvm-undname, access / virtual / class scope stripped). Output: CALIB.tsv + summary.
import json, collections, re, subprocess, sys
S='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'; W=S+'/wt_p4a12'
rec=json.load(open(S+'/p4a/r12/rec.json'))
vt=collections.defaultdict(dict)
for l in open(S+'/p4a/tv/rtti.tsv'):
    q=l.rstrip('\n').split('\t')
    if q[0]=='class' or q[4]!='0' or q[3]=='00646e45': continue   # 0x00646E45 = the string "End" read past CTCBase's 28 slots
    vt[q[5]][int(q[2])]=q[3]
bases={}; td_of={}; cls_of={}
for l in open(W+'/ghidra_out/rtti_bases.tsv'):
    q=l.rstrip('\n').split('\t')
    if q[0]=='typedesc': continue
    td_of[q[1]]=q[0]; cls_of[q[0]]=q[1]
    bases[q[0]]=[(x.rpartition('@')[0],x.rpartition('@')[2]) for x in (q[4].split(';') if len(q)>4 and q[4] else [])]
derived=collections.defaultdict(set)
for td,al in bases.items():
    for n,off in al:
        if off=='0': derived[n].add(td)
st=lambda a:(rec.get(a) or {}).get('status','')
nm=lambda a:((rec.get(a) or {}).get('names') or [''])[0]
allsyms=set()
fams=[]
for td,slots in vt.items():
    T=cls_of.get(td)
    if not T: continue
    for N,f0 in slots.items():
        if any(td_of.get(n) and N in vt.get(td_of[n],{}) for n,off in bases.get(td,[]) if off=='0'): continue   # not the introducer
        mem=[td]+[d for d in derived.get(T,()) if d in vt and N in vt[d]]
        bodies={}
        for m in mem: bodies.setdefault(vt[m][N],[]).append(cls_of.get(m,m))
        ap=[b for b in bodies if st(b)=='agree_pdb']
        if len(ap)<2: continue
        fams.append((T,N,f0,bodies,ap)); allsyms.update(nm(b) for b in bodies if nm(b).startswith('?'))
syms=sorted(allsyms)
out=subprocess.run(['llvm-undname','--no-calling-convention'],input='\n'.join(syms)+'\n',capture_output=True,text=True).stdout
dem={}
cur=None
for line in out.split('\n'):
    if line.startswith('?'): cur=line.strip()
    elif cur is not None and line.strip():
        dem[cur]=line.strip(); cur=None
def norm(s):
    if re.match(r'^\?\?_[GE]',s): return 'DELETING_DTOR'
    if s.startswith('??1'): return 'DTOR'
    d=dem.get(s,s)
    d=re.sub(r'^(public|protected|private): ','',d); d=re.sub(r'^virtual ','',d)
    # drop the class scope of the method: "ret Scope::Cls::Meth(args) const" -> "ret Meth(args) const"
    i=d.find('(')
    head,tail=d[:i],d[i:]
    # the method is the last '::' component of head at template depth 0
    depth=0; cut=-1
    for k,ch in enumerate(head):
        if ch=='<': depth+=1
        elif ch=='>': depth-=1
        elif ch==':' and depth==0 and head[k:k+2]=='::': cut=k
    if cut>=0:
        # find the start of the qualified name: scan back from cut at depth 0 to a space
        depth=0; st=0
        for k in range(cut-1,-1,-1):
            ch=head[k]
            if ch=='>': depth+=1
            elif ch=='<': depth-=1
            elif ch==' ' and depth==0: st=k+1; break
        d=head[:st]+head[cut+2:]+tail
    return d
rows=[]; C=collections.Counter()
for T,N,f0,bodies,ap in fams:
    sigs=collections.defaultdict(list)
    for b in ap: sigs[norm(nm(b))].append(b)
    base_body=f0; bn=nm(base_body)
    note=''
    if len(sigs)>1: verdict='DISAGREE'
    else:
        verdict='agree'
        # a landed introducer body under a different method name
        if st(base_body) not in ('agree_pdb','','standin','rtti_identified') and bn.startswith('?') and not bn.startswith('??_') and norm(bn).split('(')[0].split(' ')[-1]!=list(sigs)[0].split('(')[0].split(' ')[-1]:
            verdict='BASE_OTHER_NAME'; note='introducer %s %s=%s'%(st(base_body),base_body,bn[:80])
    C[verdict]+=1
    rows.append((T,str(N),f0,str(len(bodies)),str(len(ap)),verdict,' || '.join('%s [%s]'%(k,','.join(v[:4])) for k,v in sigs.items())[:600],note))
with open(S+'/p4a/r12/CALIB.tsv','w') as o:
    o.write('introducer\tslot\tintroducer_body\tn_bodies\tn_agree_pdb\tverdict\tsignatures\tnote\n')
    for r in sorted(rows,key=lambda r:(r[5]=='agree',r[0],int(r[1]))): o.write('\t'.join(r)+'\n')
print(len(fams),'families with >=2 agree_pdb bodies;',dict(C))
