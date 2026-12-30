"""expect.py: the moves of the tracker that C_NTEXT_2 must cause, derived from its own lists and HEAD's tables, then compared with the pre-check's measurement"""
import re
S='SCRATCH/'; L=S+'lanes/CD2/'; I=L+'in/C_NTEXT_2/'; T=L+'tree/rebuild/oracles/'; rows=set(open(I+'rows.txt').read().split()); out={}
import os
NH=L+'nt2/newhead/'; DN=list(open(T+'descriptive_names.tsv'))+(list(open(NH+'descriptive_names.tsv')) if os.path.isdir(NH) else [])   # rows that landed behind the lane's head
hd={l.split('\t')[0]:l.split('\t')[1] for l in DN if '\t' in l}
for l in open(I+'DESCRIPTIVE.tsv'):
    q=l.split('\t')
    if q[0] in('add','replace') and q[1] not in hd: out[q[1]]=('agree_descriptive','new descriptive line of the kit')
    if q[0]=='replace':   # had a line for its stand-in name: agree_descriptive before and after, but for a generated link-only name
        b=[x.split('\t')[2] for x in DN if x.startswith(q[1])][0]
        if 'Unproven' in hd[q[1]]: out[q[1]]=('agree_descriptive','a made-up class name before: the tracker calls it standin in spite of its line')
        if b.startswith('generated'): out[q[1]]=('agree_descriptive','generated name before')
H=[l.rstrip('\n').split('\t') for l in open(I+'HAND.tsv')][1:]; slf={}
for l in open(T+'self_symbols.tsv',errors='replace'): x=l.rstrip('\n').split('\t'); slf.setdefault(x[1],set()).add(x[0])
for o,a,b,t in H:
    if t in rows: continue
    if hd.get(t)==b:
        out[t]=('agree_descriptive','callee outside the kit, has its descriptive line at HEAD; the kit respells its caller '+o)
        for x in slf.get(b,()):
            if x[:2]=='01': out[x]=('agree_std','unwind row of '+t)
    elif t[:3]=='012' and b.startswith('__GUID_'): out[t]=('standin','data: the row '+o+' uses the name that the compiler makes for __uuidof; the made-up name goes')
# a name that a PDB has and that takes no descriptive line: agree_pdb, for a row that gets it and for a callee outside the kit whose caller in the kit now binds it
P=set()
for f in('egor_pdb_names','fablewin_pdb_names','egod_carved_names'):
    for l in open(L+'tree/ghidra_out/'+f+'.tsv',errors='replace'): P.update(x for x in l.rstrip('\n').split('\t') if x.startswith('?'))
desc={l.split('\t')[1] for l in open(I+'DESCRIPTIVE.tsv') if l.split('\t')[0] in('add','replace')}; own={}
for l in open(I+'names.txt'):
    r,n=l.rstrip('\n').split('=',1)
    if r in rows and r not in desc and n in P and r not in slf.get(n,()) and n not in open(L+f'nt2/head/{r}.cpp').read(): out[r]=('agree_pdb','own name from a PDB')
for o,a,b,t in H:
    if t not in rows and t not in out and hd.get(t) is None and b in P and t in slf.get(b,()): out[t]=('agree_pdb','callee outside the kit under its PDB name; the kit respells its caller '+o)
# a row of the kit that keeps its PDB name, while a caller in the kit gives up another name for it (00625a20)
for o,a,b,t in H:
    if t in rows and t not in out and o!=t and b in P and t in slf.get(b,()): out[t]=('agree_pdb','row of the kit with its PDB name; the kit respells its caller '+o)
# a class table with two names at HEAD, one of which the kit takes away (delete line): the one left decides; the tracker reads a table by its class, here a class with descriptive lines
B={}
for l in open(T+'reloc_bindings.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: B.setdefault(q[1],set()).add(q[0])
import os
TC=S+'codex_review/kits/C_NTEXT_2/TABLE_CHANGES.tsv'; PB=L+'C_NTEXT_2.preb.txt'; ADV=not os.path.exists(PB)   # before the build: the list in advance, the state at HEAD from the tracker's NAMES.tsv
for l in open(TC) if os.path.exists(TC) else ():
    q=l.rstrip('\n').split('\t')
    if q[0]=='delete' and q[1].startswith('??_7'):
        left=B[q[2]]-{q[1]}
        if len(left)==1 and len(B[q[2]])==2:
            c=next(iter(left))[4:].split('@')[0]
            if any('@'+c+'@@' in x for x in hd.values()): out[q[2]]=('agree_descriptive','the second name '+q[1]+' goes, '+next(iter(left))+' stays; '+c+' has descriptive lines at HEAD')
# a callee outside the kit that rows outside the kit bind by another name too keeps two names after the kit: it does not move
OB={}
for l in open(T+'reloc_bindings.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>2 and q[2] not in rows: OB.setdefault(q[1],set()).add(q[0])
new_={}
for o,a,b,t in H: new_.setdefault(t,set()).add(b)
for t in [t for t in out if t not in rows and t in new_ and OB.get(t,set())-new_[t]]: print(t,'keeps another name outside the kit:',sorted(OB[t]-new_[t])[:2]); del out[t]
W={}
for l in open(PB) if not ADV else ():
    m=re.match(r'MOVE\t(\w+)\t(\S+)\t->\t(\S+)',l)
    if m: W[m[1]]=(m[2],m[3])
if ADV:
    ST={l.split('\t')[0]:l.split('\t')[3] for l in open(L+'tree/rebuild/candidates/manual/naming/status/NAMES.tsv')}
    ST.update(l.rstrip('\n').split('\t') for l in (open(NH+'status.tsv') if os.path.isdir(NH) else ()))   # logs/tracker.txt of the landing
    M={a:v for a,v in out.items() if ST.get(a)!=v[0]}; open(L+'nt2/expected.tsv','w').write('address\tfrom\tto\n'+''.join(f'{a}\t{ST.get(a,"-")}\t{M[a][0]}\n' for a in sorted(M)))
    for a in sorted(M): print(a,ST.get(a,'-'),'->',*M[a])
    print('in advance, written',len(M),'of',len(out),'derived; same state at HEAD:',*sorted(set(out)-set(M))); raise SystemExit
for a in sorted(set(out)|set(W)): print(a,out.get(a,('-','NOT DERIVED')),W.get(a,'NOT MEASURED'),'' if a in out and a in W and out[a][0]==W[a][1] else '<<<')
if {a:v[0] for a,v in out.items()}=={a:v[1] for a,v in W.items()}: open(L+'nt2/expected.tsv','w').write('address\tfrom\tto\n'+''.join(f'{a}\t{W[a][0]}\t{W[a][1]}\n' for a in sorted(W))); print('equal, written',len(W))
