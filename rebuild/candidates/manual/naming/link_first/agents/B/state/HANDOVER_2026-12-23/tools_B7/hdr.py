# hdr.py PDIR ADDR... : a recipe without the landed description gets HEAD's leading comment block back: title first, the recipe's Leaf (or HEAD's) second; paragraphs that describe
# removed stand-ins / local models are dropped (printed), Retail-asm / Helper / Flags / Inline-budget lines are always kept
import subprocess,re,sys,os
W=os.environ['W']; P=sys.argv[1]
ST=re.compile(r'stand-in|same-TU|row-local|local (model|class|struct)|modelled local|Naming \(NF|Naming wave|Respell|Plan phase|^// (LF|NF|T3)',re.I); KEY=re.compile(r'^// ?(Retail-asm|Helper|Flags|Inline-budget|Compiler|Leaf|Pick-any)')
def paras(L):
    R=[]
    for l in L:
        if R and (l.startswith('//  ') or not re.match(r'^// ?([A-Z][\w -]{0,24}:|Leaf|Retail|Callees)',l)) and len(R)>0 and not l.startswith('// Leaf'): R[-1].append(l)
        else: R.append([l])
    return R
for a in sys.argv[2:]:
    f=subprocess.run(['git','ls-files','rebuild/src/compiled/*_%s.cpp'%a],cwd=W,capture_output=True,text=True).stdout.strip()
    h=subprocess.run(['git','show','HEAD:'+f],cwd=W,capture_output=True).stdout.decode('utf-8','replace').split('\n'); B=[]
    for l in h:
        if not l.startswith('//'): break
        B.append(l)
    t=open('%s/%s.cpp'%(P,a)).read().split('\n'); k=next(j for j,l in enumerate(t) if not l.startswith('//')); nb,rest=t[:k],t[k:]
    leaf=[l for l in nb if l.startswith('// Leaf:')] or [l for l in B if l.startswith('// Leaf:')]
    if any(' -- ' in l for l in nb[:2]): print(a,'has its title'); continue
    out=[]; ps=paras(B)
    for i,p in enumerate(ps):
        if p[0].startswith('// Leaf:'): continue
        if i and ST.search(' '.join(p)) and not KEY.match(p[0]): print(a,'dropped:',p[0][:110],'(%d lines)'%len(p)); continue
        out+=p
    out[1:1]=leaf if out else []; out=out or leaf
    ex=[l for l in nb if not l.startswith('// Leaf:') and l not in out]
    m=[] if any(l.startswith('// Model:') for l in out+ex) else ['// Model: the shared engine headers with their opt-ins.']
    open('%s/%s.cpp'%(P,a),'w').write('\n'.join(out+ex+m+rest)); print(a,'title:',out[0][:120] if out else '-')
