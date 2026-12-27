"""name_score.py LIST.tsv : evidence for a proposed name of an address, from Fable.exe and FableWin.exe. LIST: address<TAB>name[<TAB>name...].
Environment: FABLE_ROOT (checkout, default the current folder), FABLE_EXE, FABLE_PDB_DIR (folder with FableWin.exe).
Columns: address, name, PDB name sets that hold it (F FableWin, R Ego_r, D Ego_d), object and number in FableWin.pdb,
 (callers in Fable.exe, of these with a namesake in FableWin.exe that calls the name, with a namesake that does not, first five as retail calls/debug calls),
 (named callees at the address, callees the debug version has too, first three), rows next to the address: same or another debug object, size in Fable.exe/FableWin.exe.
Limits: direct calls only (E8, E9), no virtual calls; Fable.exe has functions expanded that FableWin.exe calls, so a caller without the call is a hint, not a proof
against the name; sizes in Fable.exe run to the next known start; the hash of an unnamed namespace is ignored. The callers' own names come from self_symbols.tsv."""
import struct,bisect,re,collections,sys,difflib
import os
W=os.environ.get('FABLE_ROOT','.').rstrip('/')+'/'
N=lambda s:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)
class PE:
    def __init__(s,p):
        d=s.d=open(p,'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; so=pe+24+struct.unpack_from('<H',d,pe+20)[0]; s.b=struct.unpack_from('<I',d,pe+52)[0]
        s.S=[struct.unpack_from('<IIII',d,so+40*i+8) for i in range(n)]
    def off(s,va):
        for vs,rva,rs,rp in s.S:
            if rva<=va-s.b<rva+rs: return rp+va-s.b-rva
    def calls(s,va,n,F):
        o=s.off(va); out=[]
        if o is None: return out
        for i in range(n-4):
            if s.d[o+i] in (0xE8,0xE9):
                t=(va+i+5+struct.unpack_from('<i',s.d,o+i+1)[0])&0xffffffff
                if t in F: out.append(t); continue
                q=s.off(t)
                if q is not None and s.d[q]==0xE9:
                    t=(t+5+struct.unpack_from('<i',s.d,q+1)[0])&0xffffffff
                    if t in F: out.append(t)
        return out
R=PE(os.environ['FABLE_EXE']); D=PE(os.path.join(os.environ['FABLE_PDB_DIR'],'FableWin.exe'))
st=set()
for f in ('functions.tsv','boundary-starts.tsv'):
    for l in open(W+'rebuild/manifest/'+f,errors='replace'):
        q=l.split('\t')[0]
        if re.fullmatch('[0-9a-f]{8}',q): st.add(int(q,16))
A=sorted(st); end=dict(zip(A,A[1:]+[A[-1]+16]))
own={}
for l in open(W+'rebuild/oracles/self_symbols.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1 and re.fullmatch('[0-9a-f]{8}',q[0]) and q[1]: own[int(q[0],16)]=q[1]
FW={}; FN={}; OB={}
for l in open(W+'ghidra_out/fablewin_obj_functions.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    try: va=int(q[2],16); n=int(q[3])
    except Exception: continue
    FW[va]=n; FN[va]=N(q[6]); OB[va]=(q[0].split('\\')[-1],int(q[1]))
BY=collections.defaultdict(list)
for v,n in FN.items(): BY[n].append(v)
names={k:{N(l.split('\t')[i].strip()) for l in open(W+'ghidra_out/'+f,errors='replace') if len(l.split('\t'))>i} for k,f,i in (('F','fablewin_pdb_names.tsv',1),('R','egor_pdb_names.tsv',1),('D','egod_carved_names.tsv',0))}
rc={a:R.calls(a,min(end[a]-a,60000),st) for a in A}; back=collections.defaultdict(list)
for a,c in rc.items():
    for t in c: back[t].append(a)
def score(a,n):
    n=N(n); r={'pdb':''.join(k for k in 'FRD' if n in names[k])}
    ds=BY.get(n,[]); r['obj']=OB[ds[0]] if ds else None
    ok=no=0; un=[]; fl=0
    for c in sorted(set(back[a])):
        for v in BY.get(N(own.get(c,'-')),[])[:1]:
            dc=[FN[t] for t in D.calls(v,FW[v],FW)]; x=rc[c].count(a); y=dc.count(n)
            if y: ok+=1; un.append('%08x %d/%d'%(c,x,y))
            else: no+=1; un.append('%08x %d/0!'%(c,x))
    r['callers']=(len(set(back[a])),ok,no,un[:5])
    if ds:
        mine={N(own[t]) for t in rc.get(a,[]) if t in own}; his={FN[t] for t in D.calls(ds[0],FW[ds[0]],FW)}
        r['callees']=(len(mine),len(mine&his),[x[:60] for x in sorted(mine&his)][:3]); r['fwsize']=FW[ds[0]]
    # neighbours of the retail address in the same debug object
    i=A.index(a); nb=[]
    for j in (-3,-2,-1,1,2,3):
        s=own.get(A[i+j]); 
        if s and N(s) in BY and ds: nb.append('%+d:%s'%(j,'same' if any(OB[v][0]==r['obj'][0] for v in BY[N(s)]) else 'other'))
    r['near']=' '.join(nb); r['size']=end[a]-a; return r
if __name__=='__main__':
    for l in open(sys.argv[1]):
        q=l.rstrip('\n').split('\t')
        for n in q[1:]:
            r=score(int(q[0],16),n); print('\t'.join([q[0],n[:150],r['pdb'],str(r['obj']),str(r['callers']),str(r.get('callees')),r['near'],'%d/%s'%(r['size'],r.get('fwsize'))]))
