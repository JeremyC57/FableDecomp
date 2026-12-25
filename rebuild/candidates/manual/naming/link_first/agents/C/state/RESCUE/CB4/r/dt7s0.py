"""dt7s0.py: slot-0 homes with made-up names in no kit yet -> thin row on a landed unit whose newest object defines ??_G of the class (Alloc unit first) -> in/C_DEFTAB_7/src"""
import os,re,glob,subprocess,collections,sys
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'; S='/tmp/claude-0/s/912842151751/scratchpad'
t=open(L+'r/defthin.py').read(); i=t.index('PD={}'); j=t.index('files={'); import struct
sys.path.insert(0,L+'r'); import vt; exec(t[i:j]); exec(t[t.index('def dtor'):t.index('for r,(c')])
fs=subprocess.run(['git','ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout.split(); F={os.path.basename(p)[-12:-4]:p[len('rebuild/src/'):] for p in fs}
K=set(os.path.basename(f)[:8] for f in glob.glob(L+'in/C_DEFTAB_*/src/*.cpp') if 'DEFTAB_7' not in f and 'DEFTAB_2/' not in f and 'DEFTAB_2s' not in f)
W={}
for l in open(L+'r/defslots.tsv'):
    o,c,tab,s,a,have,want=l.rstrip('\n').split('\t')
    if s=='0' and a not in K and have!=want and 'C_' not in c[:0] and '?$' not in c and want.startswith('??_G'): W[want]=(a,c,tab)
best={}
for e in os.scandir(S+'/orphan_cache'):
    a=e.name[:8]
    if a in F and e.name.endswith('.tsv'):
        m=e.stat().st_mtime
        if a not in best or m>best[a][0]: best[a]=(m,e.path)
D=collections.defaultdict(list)
for a,(m,p) in best.items():
    for l in open(p,errors='replace'):
        if l[:1]=='D' and l[2:].rstrip('\n') in W: D[l[2:].rstrip('\n')].append(a)
O=L+'in/C_DEFTAB_7/src/'
for w,(a,c,tab) in sorted(W.items(),key=lambda x:x[1][0]):
    u=[x for x in D[w] if x!=a]; u.sort(key=lambda x:(0 if '_Alloc_' in F[x] else 1 if '??0' in x else 2,x))
    print(a,c,[os.path.basename(F[x])[:-4] for x in u][:6])
    if not u: continue
    g=PD.get(w,{}); e=PD.get(w.replace('??_G','??_E',1),{}); ev=[]
    f=lambda q:', '.join(k+(' 0x'+v.upper().zfill(8) if v else '') for k,v in q.items())
    if g: ev.append(f(g)+(' has it' if len(g)==1 else ' have it'))
    if e: ev.append(f(e)+(' has' if len(e)==1 else ' have')+' the ??_E form')
    if not ev: ev=['no PDB has it; the class is the one of the table (RTTI)']; print('  NO PDB')
    dd=dtor(int(a,16)); n=c.split('@@')[0]
    open(O+a+'.cpp','w').write(f"// {n}::`scalar deleting destructor'(unsigned int) -- slot 0 of the class table 0x{tab.upper()}: run the destructor 0x{dd:08X}, then free the object when flag bit 0 is set\n// Leaf: {w}\n// Name: written by the compiler; {', '.join(ev)}.\n// TU: VC7.1 writes it beside the class table, in the unit of 0x{u[0].upper()}, included below with no code of its own (Option S).\n#include \"../src/{F[u[0]]}\"\n")
