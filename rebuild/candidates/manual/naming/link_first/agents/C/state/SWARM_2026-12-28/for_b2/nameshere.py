"""nameshere.py KIT FILE : puts FILE in place as research/rd_KIT/names_here.tsv, only if every line does nothing but bridge the number of an unnamed namespace (?A0x........, it follows from the compile path).
Each line (address TAB name, or name TAB address) must have such a number, and with the numbers left out the name must be that of the same address: at HEAD (self_symbols.tsv, the Leaf line of the
landed row, reloc_bindings.tsv) or in the kit (SELF_SYMBOLS.tsv, the Leaf line of the stage). Anything else: nothing is written, exit 1, and main decides. (main, 2026-12-29)"""
import re,sys,os,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad/'; W=S+'wt_coord/'; K,F=sys.argv[1:3]; X=S+'codex_review/kits/'+K+'/'
m=lambda s:re.sub(r'\?A0x(?:[0-9a-f]{8})?@?@','?A0x@',re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)); T={}
def add(a,s,w): T.setdefault(a.lower().replace('0x',''),{}).setdefault(m(s),w)
for l in open(W+'rebuild/oracles/self_symbols.tsv',encoding='latin-1'):
    q=l.rstrip('\n').split('\t')
    if '?A0x' in l: add(q[0],q[1],'home at HEAD')
for l in open(W+'rebuild/oracles/reloc_bindings.tsv',encoding='latin-1'):
    q=l.rstrip('\n').split('\t')
    if '?A0x' in l: add(q[1],q[0],'binding at HEAD')
if os.path.exists(X+'SELF_SYMBOLS.tsv'):
    for l in open(X+'SELF_SYMBOLS.tsv',encoding='latin-1'):
        q=l.rstrip('\n').split('\t')
        if '?A0x' in l and len(q)>1: add(q[0],q[1],'kit')
L=[l.rstrip('\n').split('\t') for l in open(F,encoding='latin-1') if l.strip()]; P=[]; bad=0
leaf=lambda t:(re.search(r'(?m)^// Leaf: *(\S+)',t) or [0,''])[1]
st={}
for d,_,fs in os.walk(X+'stage'):
    for f in fs:
        if re.search(r'[0-9a-f]{8}\.cpp$',f) and '/src/' in d+'/': st[f[-12:-4]]=os.path.join(d,f)
for q in L:
    a=[x for x in q if re.fullmatch(r'(0x)?[0-9a-fA-F]{8}',x)]; s=[x for x in q if '?' in x]
    if len(q)!=2 or len(a)!=1 or len(s)!=1: print('BAD form',q); bad+=1; continue
    A=a[0].lower().replace('0x','')
    r=subprocess.run(['git','-C',W,'ls-files','rebuild/src/*'+A+'.cpp'],capture_output=True,text=True).stdout.split()
    if r and os.path.exists(W+r[0]): add(A,leaf(open(W+r[0],encoding='latin-1').read()),'Leaf at HEAD')
    if A in st: add(A,leaf(open(st[A],encoding='latin-1').read()),'Leaf of the kit')
    w=T.get(A,{}).get(m(s[0])) if re.search(r'\?A0x[0-9a-f]{8}',s[0]) else None
    if not w and re.search(r'\?A0x[0-9a-f]{8}',s[0]):   # a landed Leaf line that stops at the number: the name must begin with it, up to and with ?A0x
        w=next(('start of the '+v for k,v in T.get(A,{}).items() if v.startswith('Leaf') and k.endswith('?A0x') and len(k)>20 and m(s[0]).startswith(k)),None)
    print('ok ' if w else 'BAD',A,w or 'no home or binding with this name',s[0][:120]); bad+=not w
if bad or not L: sys.exit('nothing written: %d lines not proven'%bad)
os.makedirs(S+'research/rd_'+K,exist_ok=True); open(S+'research/rd_'+K+'/names_here.tsv','w').write(open(F).read()); print('written',len(L))
