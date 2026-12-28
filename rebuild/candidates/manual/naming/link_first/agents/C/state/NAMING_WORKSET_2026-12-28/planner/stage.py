"""stage.py KIT DIR [TREE] (called by stage.sh): the finished texts of one kit in tree layout, its flags and what is left for a hand.
TREE: a tree in which kits of this plan have landed since ready/ was made; every text is then merged with it."""
from conf import *
import shutil
def kitfiles():
    F=C.defaultdict(list)
    for l in open(ORD+'KIT_FILES.tsv').read().split('\n')[1:]:
        if l:k,f,h=l.split('\t');F[k].append((f,h))
    return F
def source(k,f):
    """where the text of file f for kit k lies"""
    for p in(ORD+'ready_kit/%s/%s'%(k,f),ORD+'ready_fixed/%s/%s'%(k,f)):
        if os.path.exists(p):return p
    if k.startswith('C_WHDR'):return ORD+'hdr/'+f[len('rebuild/include/'):]
    p=ORD+'ready/'+f;return p if os.path.exists(p) else None
@functools.lru_cache(None)
def catkits():
    """changed flags -> the kit they land with: the kit that holds the row as W work or as a hunk, else the first kit that edits its source"""
    I=[l.split('\t') for l in open(ORD+'KIT_ITEMS.tsv').read().split('\n')[1:] if l];own={a:k for k,t,a in I if t!='N'};SX=index()[0];ed={}
    for k,v in kitfiles().items():
        for f,h in v:
            if not h.startswith('joins'):ed.setdefault(f,k)
    o=C.defaultdict(list)
    for l in open(ORD+'CATALOG.tsv').read().split('\n')[1:]:
        if l:a=l.split('\t')[0];o[own.get(a) or ed.get(SX.get(a))].append(l)
    return o
def catalog(k):return catkits().get(k,[])
def main(k,d,tree=None):
    notrunning()
    F=kitfiles()
    if k not in F:raise SystemExit('no such kit: '+k)
    d=os.path.abspath(d)+'/';tree=os.path.abspath(tree)+'/' if tree else None;n=C.Counter()
    if d.startswith(W) or d.startswith('/home/user/'):raise SystemExit('DIR lies in a repository: not written')
    order={l.split('\t')[2]:l.split('\t') for l in open(ORD+'ORDER.tsv').read().split('\n')[1:] if l}
    if order[k][3]=='open kit' and not os.path.isdir(ORD+'ready_fixed/'+k):print('%s is an open kit with its own draft: nothing of it is here'%k);return
    for f,h in F[k]:
        now=rd(tree+f) if tree and os.path.exists(tree+f) else None
        if h.startswith('joins'):wr(d+f,now if now is not None else wt(f));n['unedited thin rows']+=1;continue
        p=source(k,f)
        if not p:print('LOOK\t%s\tno text: %s'%(f,h));n['without a text']+=1;continue
        t=rd(p);w=wt(f)
        if now is not None and w is not None and now!=w:
            t,c=merge3(t,w,now);n['merged with the tree']+=1
            if c:print('CONFLICT\t%s\t%d places with <<<<<<<'%(f,c));n['conflicts']+=1
        wr(d+f,t);n['files']+=1
    c=catalog(k)
    if c:wr(d+'CATALOG_EDITS.tsv','address\tfield\told\tnew\n'+'\n'.join(c)+'\n');n['changed flags']=len(c)
    A={l.split('\t')[2] for l in open(ORD+'KIT_ITEMS.tsv').read().split('\n') if l.startswith(k+'\t')}
    for g,x in KITNOTE:
        if A&set(g.split()):print('NOTE\t%s\t%s'%(','.join(sorted(A&set(g.split()))),x))
    if any(p and p.endswith('.cpp') and 'C3DVector.h"' in rd(p) for p in(source(k,f) for f,h in F[k] if not h.startswith('joins'))):print('NOTE\t-\tpacking trap: a header that brings C3DVector.h in above a row\'s own pack(1) include moves members silently: #define FABLE_RETAIL_C3DVECTOR_PACKED first')
    for g,x in KITNOTE2:
        if k.startswith(g):print('NOTE\t-\t'+x)
    for l in open(ORD+'NOHOME.tsv').read().split('\n')[1:]:
        if l[:8] in A:print('READ\t'+l)
    for l in open(ORD+'ASK.tsv').read().split('\n')[1:] if os.path.exists(ORD+'ASK.tsv') else ():
        if l[:8] in A:print('NEED\t'+l)
    H=[l.split('\t') for l in open(ORD+'HOW_KIT.tsv').read().split('\n')[1:] if l.startswith(k+'\t')]
    for s in('how','check','not applicable','derived','auto','note'):
        x=[h for h in H if h[3]==s]
        if x:print('\n## %s: %d'%({'how':'TO DO BY HAND','check':'LINE CHANGED, BUT THE EDIT ASKS FOR MORE','not applicable':'EDITS THAT DID NOT FIT','derived':'names put in by the script, look at them','auto':'done by script, proved by compile','note':'remarks (done)'}[s],len(x)))
        for h in x:print('%s\t%s\t%s'%(h[1].replace('rebuild/','',1),h[2],h[4]))
    print('\n%s -> %s: %s; needs before it: %s'%(k,d,dict(n),order[k][13]))
if __name__=='__main__':
    if len(sys.argv)<3:raise SystemExit(__doc__)
    main(*sys.argv[1:4])
