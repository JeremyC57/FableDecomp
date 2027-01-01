"""anondup.py EXTRA_DIR : names with a per-file ?A0x hash in DESCRIPTIVE.tsv: no line where a PDB set holds the name (hash apart), else one line with the row's own compiled name."""
import sys,re
d=sys.argv[1].rstrip('/')+'/'; L=open(d+'DESCRIPTIVE.tsv',encoding='latin1').read().split('\n'); lab={l.split('\t')[0]:l for l in open(d+'LABELS.tsv',encoding='latin1')}
import os,glob
S=os.environ['S']; W=(os.environ.get('W') or S+'/wt_ed2').rstrip('/')+'/'; PART=re.search(r'kit_C_ONE_(\w+)/',d).group(1); st=S+'/lanes/ED2/n1/w/'+PART+'/'
A=lambda s: re.sub(r'\?A0x[0-9a-f]{0,8}@','?A0x@',s); P=set()
for f in ('egor_pdb_names','fablewin_pdb_names','egod_carved_names'):
    for l in open(W+'ghidra_out/%s.tsv'%f,encoding='latin1'):
        if '?A0x' in l: P|={A(s) for s in re.split(r'[\t\n]',l) if '?A0x' in s}
def leaf(a):    # the row's own compiled name: the Leaf line of the stage, else of HEAD
    for b in (st,W):
        for q in glob.glob(b+'rebuild/src/compiled/*/*/*_'+a+'.cpp'):
            for l in open(q,encoding='latin1'):
                if l.startswith('// Leaf:'): return l[8:].split()[0]
LS={(q[0],q[1]) for q in (l.rstrip('\n').split('\t') for l in open(W+'rebuild/oracles/local_statics.tsv',encoding='latin1')) if len(q)>1}
def loc(s):     # ?name@?N??proc@Class@@..: a static of a function that a PDB lists
    m=re.match(r'\?(\w+)@\?\w+\?\?(\w+)@((?:\w+@)*)@',s); return bool(m) and (m[1],'::'.join([x for x in m[3].split('@') if x][::-1]+[m[2]])) in LS
OLD={l.split('\t')[0]:l.split('\t')[1] for l in open(W+'rebuild/oracles/descriptive_names.tsv',encoding='latin1') if l.count('\t')>1}
drop=set(); out=[]; seen=set(); BND={}
for l in open(W+'rebuild/oracles/reloc_bindings.tsv',encoding='latin1'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1 and '?A0x' in q[0]: BND.setdefault((q[1].lower(),A(q[0])),q[0])
for i,l in enumerate(L):      # HEAD's descriptive line of a data address whose new name a PDB holds goes
    q=l.split('\t')
    if q[0]=='replace' and len(q)>4 and ('?A0x' in q[2] and A(q[2]) in P or loc(q[2])):
        L[i]='\t'.join(('delete',q[1],OLD[q[1]],'proven-name','the name is '+q[2]+(' (static of the function in rebuild/oracles/local_statics.tsv)' if loc(q[2]) else ' (PDB name set, file hash apart)')+' was:'+OLD[q[1]])); print('delete, proven:',q[1])
for l in L:
    q=l.split('\t')
    if q[0]!='add' or '?A0x' not in q[2]: out.append(l); continue
    a=q[1]
    if A(q[2]) in P: drop.add(l); print('proven by a PDB set, no descriptive line:',a) if a not in seen else None; seen.add(a); continue   # the tracker bridges the per-file hash itself
    s=leaf(a)
    if s is None:      # a data address: the spelling that a landed row already binds (file hash apart), as descriptive_names.tsv has them; else the kit's own
        s=BND.get((a,A(q[2]))) or q[2]
    assert s and A(s)==A(q[2]) and '?A0x@' not in s,('own name',a,s)
    if a in seen: continue
    seen.add(a); q[2]=s; out.append('\t'.join(q)); print('own hash of the row:',a,re.search(r'A0x\w{8}',s).group())
L=out; drop=set(); open(d+'DESCRIPTIVE.tsv','w',encoding='latin1').write('\n'.join(L))
# HEAD's descriptive line of an address whose own name changes to a name of a PDB name set goes (delete, column 5 was:<old>); without a PDB set it is only reported
L=[l for l in L if l not in drop]; done={l.split('\t')[1] for l in L[1:] if l.count('\t')>1}
H={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open(W+'rebuild/oracles/descriptive_names.tsv',encoding='latin1') if l.count('\t')>1}
new={a:l.rstrip('\n').split('the compiled name of the row is ')[-1] for a,l in lab.items() if 'the compiled name of the row is ' in l}
for l in open(S+'/lanes/ED2/n1/ADDR.tsv',encoding='latin1'):      # data addresses of the part
    q=l.rstrip('\n').split('\t')
    if q[-1]=='C_ONE_'+PART and q[0]>='01230000' and '?A0x' not in q[2]: new.setdefault(q[0],q[2])
cand={a:n for a,n in new.items() if a in H and H[a][1]!=n and a not in done}
sets={}
for f,p in (('ego_r','egor_pdb_names.tsv'),('fablewin','fablewin_pdb_names.tsv'),('ego_d','egod_carved_names.tsv')):
    want=set(cand.values())
    for l in open(W+'ghidra_out/'+p,encoding='latin1'):
        for w in want:
            if w in l and re.search(r'(?:^|\s)'+re.escape(w)+r'(?:\s|$)',l): sets.setdefault(w,set()).add(f)
add=[]
for a,n in sorted(cand.items()):
    if n not in sets: print('NO PDB SET for the new name, line not written:',a,n); continue
    add.append('\t'.join(('delete',a,H[a][1],'proven-name','the name is '+n+' ('+', '.join(sorted(sets[n]))+' name set) was:'+H[a][1]))); print('delete',a,sorted(sets[n]))
if add:
    while L and not L[-1]: L.pop()
    open(d+'DESCRIPTIVE.tsv','w',encoding='latin1').write('\n'.join(L+add)+'\n')
