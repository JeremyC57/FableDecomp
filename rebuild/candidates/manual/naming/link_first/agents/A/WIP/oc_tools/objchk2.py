import re,collections,subprocess
src=open('tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/home_change.py').read(); i=src.index('MAY = ('); j=src.index('\ndef ',i)
may={}; pend=[]
for l in src[i:j].splitlines():
    a=re.findall(r"'([0-9a-f]{8})'",l.split('#')[0]); c=l.split('#',1)[1].strip() if '#' in l else ''
    if not a and c: head=c
    pend+=a
    if a:
        for x in pend: may[x]=c or '(under) '+head
        pend=[]
names={}
for l in open('rebuild/oracles/self_symbols.tsv',errors='replace'):
    q=l.rstrip('\r\n').split('\t')
    for x,y in zip(q,q[1:]):
        if re.fullmatch('[0-9a-f]{8}',x) and y.startswith('?'): names[x]=y
import csv
for l in open('rebuild/candidates/manual/naming/status/NAMES.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1 and q[1].startswith('?'): names.setdefault(q[0],q[1])
D=collections.defaultdict(lambda: collections.defaultdict(list))
for t in ('egor','fablewin'):
    for l in open('ghidra_out/%s_obj_functions.tsv'%t,errors='replace'):
        q=l.rstrip('\n').split('\t')
        if len(q)>6: D[t][q[6]].append((q[0].split('\\')[-1],q[5]))
S=sorted({names[a] for a in may if a in names}); 
out=subprocess.run(['llvm-undname','--no-calling-convention','--no-access-specifier','--no-return-type','--no-member-type','--no-variable-type'],input='\n'.join(S)+'\n',capture_output=True,text=True).stdout.split('\n\n')
U={}
for b in out:
    p=b.strip().splitlines()
    if len(p)==2: U[p[0]]=p[1]
def norm(s):
    s=re.sub(r"\b(class|struct|enum|virtual|static|public|private|protected|__thiscall|__cdecl|__fastcall)\b:?",'',s).replace(' ','')
    d=0; r=''
    for ch in s:          # drop template arguments and the parameter list
        if ch=='<': d+=1
        elif ch=='>': d-=1
        elif d==0:
            if ch=='(' : break
            r+=ch
    return r
miss=bad=0
for a,c in sorted(may.items()):
    s=names.get(a)
    if not s: miss+=1; continue
    want=norm(U.get(s,'?'))
    for t in ('egor','fablewin'):
        e=D[t].get(s,[]); w=[(o,p) for o,p in e if norm(p)!=want and 'operator' not in p and "'" not in p]
        if w: bad+=1; print(a,t,want[:60],'real objects',sorted({o for o,p in e if (o,p) not in w}),'folded',[(o,p[:50]) for o,p in w][:4],'|',c[:230])
print('rows',len(may),'without name',miss,'rows with foreign lines',bad)
