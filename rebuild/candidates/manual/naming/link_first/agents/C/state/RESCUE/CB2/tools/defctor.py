"""defctor.py KIT.. : every default constructor that the kit puts at an address: is its body written out (X::X() ... { or X() ... { in a class), or does the compiler make it?"""
import sys,re,os,glob,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; W=S+'wt_cb2_h/rebuild/'
nc=lambda t: re.sub(r'//[^\n]*|/\*.*?\*/','',t,flags=re.S)
cat={}
def leaf(f):
    m=re.search(r'^// Leaf: (\S+)',open(f,errors='replace').read(),re.M) if os.path.exists(f) else None; return m and m.group(1)
for l in open(S+'wt_cb2_g/rebuild/oracles/self_symbols.tsv'):
    q=l.rstrip('\n').split('\t'); cat[q[0]]=q[1] if len(q)>1 else ''
for K in sys.argv[1:]:
    R=L+'r/%s/'%K; new=dict(l.rstrip('\n').split('\t')[:2] for l in open(R+'new_names.tsv') if '\t' in l) if os.path.exists(R+'new_names.tsv') else {}
    n=0; bad=[]
    for a in open(R+'in.txt').read().split():
        s=leaf(R+'e/%s.cpp'%a) or new.get(a) or cat.get(a,''); m=re.match(r'\?\?0(\?\$)?(\w+)@.*@@[QIA]AE@XZ$',s) or re.match(r'\?\?0(\?\$)?(\w+)@@[QIA]AE@XZ$',s)
        if not m: continue
        n+=1; c=m.group(2); p=R+'e/%s.cpp'%a; seen=set(); todo=[p]; hit=None; T=''
        while todo and len(seen)<400:
            f=todo.pop()
            if f in seen or not os.path.exists(f): continue
            seen.add(f); t=open(f,errors='replace').read(); x=nc(t)
            if re.search(r'(?<![~\w])%s\s*\(\s*(void)?\s*\)\s*(:[^;{}]*)?\{'%c,x): hit=hit or f
            for i in re.findall(r'#include "([^"]+)"',t):
                b=os.path.basename(i)
                if 'src/compiled' in i:
                    k=R+'e/'+b[-12:]; todo.append(k if os.path.exists(k) else W+i[3:])
                else:
                    h=R+'inc/'+i; todo.append(h if os.path.exists(h) else W+'include/'+i)
        if not hit: bad.append((a,s))
        else: print(K,a,'written in',os.path.basename(hit),s[:70])
    print(K,'default constructors',n,'without a written body',len(bad)); [print('   NO BODY',*b) for b in bad]
