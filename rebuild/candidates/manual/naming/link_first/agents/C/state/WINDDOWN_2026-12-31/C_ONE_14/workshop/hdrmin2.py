"""hdrmin.py STAGE [HDRTREE..] : puts into STAGE/rebuild/include only the shared headers whose new switches (.._ONE) the texts of STAGE use, with only these blocks. Source: the first HDRTREE that has the
header with the switch (default t/hdr). Proof per header: with every new block taken out again it is HEAD's file, byte for byte."""
import sys,re,glob,os
W=os.environ['W']+'/rebuild/include/'
def strip(s,keep,idx=False):
    out=[];st=[];at=[]
    for i,l in enumerate(s.split('\n')):
        m=re.match(r'\s*#\s*(if\w*)\b\s*(.*?)\s*$',l)
        if m:
            n=re.match(r'(FABLE_RETAIL_\w+_ONE\d?)\b',m[2]); w=n[1] if n else None
            if w and w not in keep and w in NEW: st.append(('drop' if m[1]=='ifdef' else 'unwrap')); assert m[1] in('ifdef','ifndef'),l; continue
            st.append('')
        elif re.match(r'\s*#\s*endif',l):
            x=st.pop()
            if x: continue
        elif re.match(r'\s*#\s*(else|elif)',l) and st and st[-1]: raise SystemExit('else in a new block: '+l)
        if 'drop' in st: continue
        out.append(l); at.append(i)
    return at if idx else '\n'.join(out)
rd=lambda p:open(p,encoding='latin1',newline='').read()
st=sys.argv[1].rstrip('/'); trees=sys.argv[2:] or ['t/hdr']
use=set()
for p in glob.glob(st+'/rebuild/src/compiled/*/*/*.cpp'): use|=set(re.findall(r'#define\s+(FABLE_RETAIL_\w+_ONE\d?)\b',rd(p)))
out=st+'/rebuild/include/'; os.makedirs(out+'engine',exist_ok=True)   # t/hdrmin2.py: hdrmin.py that also takes headers beside engine/
for p in glob.glob(out+'*.h')+glob.glob(out+'engine/*.h'): os.remove(p)
done={};n=0
for t in trees:
    for p in sorted(glob.glob(t+'/rebuild/include/engine/*.h')+glob.glob(t+'/rebuild/include/*.h')):
        b=os.path.relpath(p,t+'/rebuild/include')
        if os.path.islink(p) or not os.path.exists(W+b): continue
        s=rd(p); h=rd(W+b); NEW=set(re.findall(r'FABLE_RETAIL_\w+_ONE\d?\b',s))-set(re.findall(r'FABLE_RETAIL_\w+_ONE\d?\b',h)); k=(NEW&use)-set(done)
        if not k: continue
        at=strip(s,set(),True); L=s.split('\n'); hl=h.split('\n')
        if len(at)==len(hl) and all(L[i].strip()==x.strip() for i,x in zip(at,hl)):            # only the indent of a line was lost
            for i,x in zip(at,hl): L[i]=x
            s='\n'.join(L)
        # an assert below an inserted block is pinned to its HEAD line: the pin must name exactly that line
        pin=lambda x:re.sub(r'FABLE_STATIC_ASSERT_AT\((\d+), ',lambda m:'FABLE_STATIC_ASSERT(' if h.count('\n',0,h.find('FABLE_STATIC_ASSERT('))+1==int(m[1]) else m[0],x)
        assert pin(strip(s,set()))==h,('not HEAD when stripped',t,b)
        assert not os.path.exists(out+b),('two sources',b)
        open(out+b,'w',encoding='latin1',newline='').write(strip(s,k)); n+=1
        for x in k: done[x]=b
print('headers',n,'switches',len(done),'| used, no block:',sorted(x for x in use-set(done) if not os.system('! grep -rq %s %s'%(x,W))))
