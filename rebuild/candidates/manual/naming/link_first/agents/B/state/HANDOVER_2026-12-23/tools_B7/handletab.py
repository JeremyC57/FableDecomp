# handletab.py K : per row the copies of ~CEnginePrimitiveHandle, its ??_G and its ??_7 before (hh/) and after (no/): bytes v the homes 0041c4a0 / 0041c500, slots of the table
import sys,re,subprocess,os
B='LANEROOT/p9_b7/'; K=B+sys.argv[1]+'/'; CC=os.environ['W']+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/comdat_cmp.py'
D='??1CEnginePrimitiveHandle@@UAE@XZ'; G='??_GCEnginePrimitiveHandle@@UAEPAXI@Z'; V='??_7CEnginePrimitiveHandle@@6B@'; H={D:K+'homes/0041c4a0.obj',G:K+'homes/0041c500.obj'}
def syms(o):
    t=subprocess.run(['llvm-readobj','--symbols','--sections','--section-symbols',o],capture_output=True,text=True).stdout; S={}; Z={}
    for m in re.finditer(r'Number: (\d+)\n.*?RawDataSize: (\d+)',t,re.S): Z[m[1]]=int(m[2])
    for b in t.split('Symbol {')[1:]:
        n=re.search(r'Name: (\S+)',b); s=re.search(r'Section: \S+ \((-?\d+)\)',b)
        if n and s and int(s[1])>0 and n[1] in (D,G,V): S[n[1]]=Z.get(s[1])
    return S
def body(o,s):   # bytes with the relocated fields masked, and the relocation names: the selection (strong home, pick-any copy) is left out
    t=subprocess.run(['llvm-objdump','-dr',o],capture_output=True,text=True).stdout; i=t.index('<%s>:'%s); t=t[i:].split('\n\n')[0]; r=[x.split()[-1] for x in t.split('\n') if 'IMAGE_REL' in x]
    return [re.sub(r'<.*','',l.split(':',1)[1]).strip() for l in t.split('\n')[1:] if 'IMAGE_REL' not in l and ':' in l],r
def size(o,s):
    t=subprocess.run(['llvm-objdump','-d',o],capture_output=True,text=True).stdout; t=t[t.index('<%s>:'%s):].split('\n\n')[0].split('\n'); l=t[-1] if t[-1].strip() else t[-2]; a,b=l.split(':',1); return int(a,16)+len(re.findall(r'(?:^| )([0-9a-f]{2})(?= |\t|$)',b.split('\t')[0]))
def slots(o):
    t=subprocess.run(['llvm-readobj','--relocations','--symbols','--expand-relocs',o],capture_output=True,text=True).stdout
    for b in t.split('Symbol {')[1:]:
        if 'Name: %s\n'%V in b:
            m=re.search(r'Section: \S+ \((\d+)\)',b)
            if m: return len(re.findall('Offset',re.search(r'Section \(%s\) \S+ \{(.*?)\n  \}'%m[1],t,re.S)[1]))
def c(o,S,s):
    if s not in S: return 'none'
    if s==V: n=slots(o); return '%d slot%s'%(n,'' if n==1 else 's')
    return '%d'%size(o,s)+(' = home' if body(o,s)==body(H[s],s) else '')
print('| Row | ~CEnginePrimitiveHandle | its `??_G` | its class table |\n|---|---|---|---|')
for a in open(K+'A.txt').read().split():
    o,n=K+'hh/%s.obj'%a,K+'no/%s.obj'%a; x,y=syms(o),syms(n); cell=lambda s:(lambda p,q:p if p==q else p+' -> '+q)(c(o,x,s),c(n,y,s))
    print('| 0x%s | %s | %s | %s |'%(a.upper(),cell(D),cell(G),cell(V)))
