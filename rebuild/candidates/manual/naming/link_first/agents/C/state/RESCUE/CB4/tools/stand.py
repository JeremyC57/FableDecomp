"""stand.py KIT QLOG...: names.txt from q.py logs (own new names where they differ from HEAD's) and the comment lines of in/KIT/src that still hold an old stand-in token (class or function word of the old own name or of an old callee name that the new names do not have)"""
import sys,os,re,glob,pickle,ast
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB4'; K=sys.argv[1]; I=f'{L}/in/{K}'
P=pickle.load(open(sorted(glob.glob(L+'/r/pairs_*.pkl'),key=os.path.getmtime)[-1],'rb'))[0]
own={}; cal={}; r=None
for f in sys.argv[2:]:
    for l in open(L+'/r/'+f):
        m=re.match(r'([0-9a-f]{8}) SAME (\[.*\])',l)
        if m: r=m[1]; own[r]=ast.literal_eval(m[2]); cal[r]=[]
        elif re.match(r'[0-9a-f]{8} ',l): r=None
        elif r and l.startswith('    callee '): a,b=l.strip()[7:].split(' -> '); cal[r].append((a.strip(),b.strip()))
W=lambda n:set(re.findall(r'[A-Za-z_]\w{3,}',re.sub(r'\?A0x\w+','',n)))
out=open(I+'/names.txt','w')
for r in open(I+'/rows.txt').read().split():
    if r not in own: print('no result',r); continue
    old=P.get(r+'#self') or ''; n=own[r]
    if len(n)>1: n=[x for x in n if x==old] or n; 
    if len(n)>1: print('own?',r,n)
    if n[0]!=old: out.write(r+'='+n[0]+'\n')
    st=W(old)-W(n[0])
    for a,b in cal[r]: st|=W(a)-W(b)
    st-={'std','YIXPAU','YAXPAU'}
    t=open(f'{I}/src/{r}.cpp').read()
    for k,l in enumerate(t.split('\n')):
        i=l.find('//'); 
        if i<0 or re.match(r'//\s*Leaf:',l): continue
        c=l[i:]; h=[w for w in st if re.search(r'\b'+re.escape(w)+r'\b',c)] or re.findall(r'\b\w+_00[0-9a-f]{6}\b|link-only|placeholder|catalog label|stand-in|vfunc_\d+',c)
        if h: print(r,k+1,sorted(set(h)),'|',l.strip()[:210])
