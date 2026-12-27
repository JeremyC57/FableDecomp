"""twoname.py [-b BASEKIT,..] KIT.. : addresses that would keep two names after the kit (the tracker of the pre-check stops there). For every call or table pair of the kit (r/KIT/pairs.tsv: row, old, new, target)
the new name is held against the home's name after the kit (HAND0.tsv / new_names.tsv, else HEAD's self) and, for a target without a row, against the names other rows keep. Base kits are applied first. cwd: a tree at HEAD."""
import sys,os
R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/'; a=sys.argv[1:]; base=[]
if a and a[0]=='-b': base=a[1].split(','); a=a[2:]
S={}; B={}
for l in open('rebuild/oracles/self_symbols.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: S[q[0]]=q[1]
for l in open('rebuild/oracles/reloc_bindings.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>2: B.setdefault(q[1].lower().replace('0x',''),{})[q[0]]={x for x in q[2].replace(',',' ').split()}
import re,subprocess
FILES={l[-12:-4]:l for l in subprocess.run(['git','ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout.split('\n') if l.endswith('.cpp')}
N=lambda s:s.replace('??_E','??_G',1)
def rd(p): return [l.rstrip('\n').split('\t') for l in open(p,errors='replace')] if os.path.exists(p) else []
def load(k):
    d=R+k+'/'; own={q[0]:q[1] for q in rd(d+'new_names.tsv') if len(q)>1}; own.update({a:n for a,(o,n) in __import__('hand0').own(d).items()})
    P=[q for q in rd(d+'pairs.tsv') if len(q)>3]; I=set(open(d+'in.txt').read().split())
    if not os.path.exists(d+'pairs.tsv'): print(k,'NO pairs.tsv: go.sh first')
    elif any(os.path.getmtime(d+'e/'+x)>os.path.getmtime(d+'pairs.tsv') for x in os.listdir(d+'e') if x.endswith('.cpp')): print(k,'NOTE texts newer than pairs.tsv')
    return own,P,I
def apply(own,P):
    for x,n in own.items():
        if x in S or n: S[x]=n
    for r,o,n,t in (q[:4] for q in P):
        t=t.lower().replace('0x',''); b=B.setdefault(t,{})
        if o in b: b[o].discard(r); b[o] or b.pop(o)
        b.setdefault(n,set()).add(r)
for k in base: own,P,I=load(k); apply(own,P)
for k in a:
    import copy
    s0,b0=dict(S),copy.deepcopy(B); own,P,I=load(k); apply(own,P); n=0
    for t in sorted({q[3].lower().replace('0x','') for q in P}|set(own)):
        if not S.get(t) and t in FILES:   # 2026-12-27, C_TAVERN_1 007d5e80: a row without a line in self_symbols.tsv has its name in the Leaf line
            m=re.search(r'(?m)^// Leaf:\s*(\?\S+)',open(FILES[t],errors='replace').read())
            if m: S[t]=m[1]; s0.setdefault(t,m[1])
        new={q[2] for q in P if q[3].lower().replace('0x','')==t}; h=S.get(t); rest=set(B.get(t,{}))
        if h: bad={x for x in rest|new if N(x)!=N(h)}; hb={x for x in b0.get(t,{}) if N(x)!=N(s0.get(t,''))}
        else: bad=(rest|new) if len({N(x) for x in rest|new})>1 else set(); hb=set(b0.get(t,{})) if len({N(x) for x in b0.get(t,{})})>1 else set()
        fresh=(bad&new) or (t in own and bad)
        ok=[q for q in rd(R+k+'/TWONAME_OK.tsv') if q[0]==t]   # main, 2026-12-27: single cases that main accepted; the names must be exactly the listed ones and each listed witness must hold its name at HEAD
        if bad and (bad-hb or fresh) and len(ok)==1 and len(ok[0])==6:
            _,n1,w1,n2,w2,why=ok[0]
            if rest|new|({h} if h else set())=={n1,n2} and n1!=n2 and w1 in b0.get(t,{}).get(n1,()) and w2 in b0.get(t,{}).get(n2,()) and why: print('LISTED',k,t,'accepted by list:',n1[:90],'|',n2[:90]); continue
            print('LIST',k,t,'the line in TWONAME_OK.tsv does not fit')
        if bad and (bad-hb or fresh):   # main, 2026-12-27, C_PGUI_1 004387f0: r/KIT/TWONAME_OK.txt holds the whole text of a line that main accepted (names and witnesses not shortened)
            full=' '.join(['TWO',k,t,'home','in the kit' if t in own else 'no row' if not h else 'outside',h or '-','| other:',str([(x,sorted(B.get(t,{}).get(x,()))) for x in sorted(bad)])])
            if os.path.exists(R+k+'/TWONAME_OK.txt') and full in open(R+k+'/TWONAME_OK.txt').read().split('\n'): print('LISTED',full[4:]); continue
            if os.environ.get('TWONAME_FULL'): print('FULL',full)
            print('TWO',k,t,'home','in the kit' if t in own else 'no row' if not h else 'outside',(h or '-')[:90],'| other:',[(x[:90],sorted(B.get(t,{}).get(x,()))[:4]) for x in sorted(bad)][:4]); n+=1
    print(k,'addresses with two names',n); S,B=s0,b0
