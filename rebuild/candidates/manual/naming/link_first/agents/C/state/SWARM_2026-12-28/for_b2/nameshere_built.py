"""nameshere_built.py KIT LV [OUT]: names_here list from the BUILT objects: every kit name (SELF_SYMBOLS.tsv) with a ?A0x number, as the objects of this folder spell it.
Own name of a row: "address TAB name" from the row's own object; the same function named in another object: "name TAB address". Then nameshere.py KIT OUT checks and installs it."""
import re,sys,glob
S='/tmp/claude-0/s/912842151751/scratchpad/'; K,LV=sys.argv[1:3]; O=sys.argv[3] if len(sys.argv)>3 else S+'tmp1/nh_%s.tsv'%K
m=lambda s:re.sub(r'\?A0x[0-9a-f]{8}','?A0x#',s); want={}; rows={}
for l in open(S+'codex_review/kits/%s/SELF_SYMBOLS.tsv'%K,encoding='latin-1'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1 and '?A0x' in q[1]:
        if m(q[1]) in want and want[m(q[1])]!=q[0]: print('TWO ADDRESSES',m(q[1])[:120]); sys.exit(1)
        want[m(q[1])]=q[0]; rows[q[0]]=m(q[1])
import subprocess,os   # rows without a line in SELF_SYMBOLS.tsv: the name of HEAD's Leaf line / self_symbols.tsv
W=S+'wt_coord/'; HS={}
for l in open(W+'rebuild/oracles/self_symbols.tsv',encoding='latin-1'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: HS.setdefault(q[0],q[1])
have={l.split('\t')[0] for l in open(S+'codex_review/kits/%s/SELF_SYMBOLS.tsv'%K,encoding='latin-1')}
for a in open(S+'codex_review/kits/%s/rows.txt'%K).read().split():
    if a in have: continue
    f=subprocess.run(['git','-C',W,'ls-files','rebuild/src/*'+a+'.cpp'],capture_output=True,text=True).stdout.split()
    st=S+'codex_review/kits/%s/stage/'%K; x=re.search(r'(?m)^// Leaf: *(\S+)',open((st if f and os.path.exists(st+f[0]) else W)+f[0],encoding='latin-1').read()) if f else None
    n=HS.get(a) or (x and x[1])
    if n and '?A0x' in n: want.setdefault(m(n),a); rows[a]=m(n)
hd={}   # callees outside the kit: HEAD's tables, only when the name without the number has ONE address there
for f,i,j in (('self_symbols.tsv',1,0),('reloc_bindings.tsv',0,1)):
    for l in open(W+'rebuild/oracles/'+f,encoding='latin-1'):
        q=l.rstrip('\n').split('\t')
        if len(q)>1 and '?A0x' in q[i]: hd.setdefault(m(q[i]),set()).add(q[j].lower().replace('0x',''))
amb=sorted(k for k in hd if len(hd[k])>1 and k not in want)
for k,v in hd.items():
    if len(v)==1: want.setdefault(k,min(v))
own={}; oth=set()
for o in glob.glob(LV+'/*/*/*/????????.obj'):
    a=o[-12:-4]; b=open(o,'rb').read()
    if b'?A0x' not in b: continue
    for s in {x.decode() for x in re.findall(rb'[?@$A-Za-z0-9_]+',b) if b'?A0x' in x}:
        if want.get(m(s))==a: own.setdefault(a,set()).add(s)
        elif m(s) in want: oth.add((s,want[m(s)]))
two=[a for a in own if len(own[a])!=1]; mis=sorted(set(rows)-set(own))
open(O,'w').write(''.join('%s\t%s\n'%(a,min(own[a])) for a in sorted(own))+''.join('%s\t%s\n'%x for x in sorted(oth)))
print('names with a number',len(rows),'own found',len(own),'in other objects',len(oth),'two spellings',two,'not found',mis,'->',O); sys.exit(bool(two or mis))
