"""compose.py ROWS.txt : k10/r recipes + landed comment paragraphs -> k10/src/<a>.cpp ; hand-edited rows are taken as they are"""
import re,subprocess,sys,glob
sys.path.insert(0,'/opt/fable_lane/p9_b4/w2/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); from objeq_rename import coff
K='/opt/fable_lane/p9_b4/k10/'; HAND=set(sys.argv[2].split(',')) if len(sys.argv)>2 else set(); TOP=set(sys.argv[3].split(',')) if len(sys.argv)>3 else set()
ls=subprocess.run(['git','ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout.split('\n')
D={'__uninitialized_copy':'copy-construct [first, last) into raw storage at result and return the end','__uninitialized_fill_n':'copy-construct n copies of x into raw storage at first and return the end',
'uninitialized_fill_n':'fill n raw elements with x and return the end','__destroy_aux':'run the destructor of every element of [first, last)','__copy_backward':'copy [first, last) so that it ends at result',
'_M_insert_overflow':'grow to size + max(size, n), copy both halves and construct the new elements between them','_M_fill_insert':'insert n copies of x at pos','push_back':'append x, growing through _M_insert_overflow when full','operator=':'copy the elements of x, reusing the storage when it is large enough','_Construct':'copy-construct one element at p from x','sort_heap':'pop the largest element to the end until the heap [first, last) is sorted','fill':'assign x to every element of [first, last)','reserve':'grow the capacity to n and move the elements'}
FIX=[('; concrete identity uncertain except cited caller.','.'),('call offsets; uncertain element identity.','call offsets.'),(' (this chunk).','.'),('is a stand-in (NAME_FIXES). The twin','was a stand-in; that row now binds this spelling. The twin'),('(declares exactly this `Destroy_009f6e00(first, last,\n//   const SAllocatorTag&)` for its LoadedEventPackages vector)','(its LoadedEventPackages vector)'),(', landed as UninitCopy_SPairCSecond_0099ec30Long)',', landed)'),('element is an 8-byte pair<CCharString, 4-byte value> (the map\'s entries; the value type is not recoverable).','element is pair<CCharString, float>: the one caller, 0x00A50BF0, binds this function under that type.')]
def arg0(t):
    d=0
    for i,c in enumerate(t):
        d+=(c=='<')-(c=='>')
        if c==',' and d==0: t=t[:i]; break
    return re.sub(r'\s*\*$','',t.strip())
KEEP=('Retail','Identity','Name','Callers','Caller','Callees','Callee','Layout','Element','Flags')
for a in open(sys.argv[1]).read().split():
    r=open(K+'r/%s.cpp'%a).read(); o=glob.glob(K+'g/%s_n/*.obj'%a)[0]
    lf=re.search(r'^// Leaf: (\S+)',r,re.M)[1]; c=[x['name'] for x in coff(o)[1].values() if x['sec']>0 and x['cls']==2 and x['name'].startswith(lf)]; assert len(c)==1,(a,lf,c)
    if a in TOP: pass
    elif a in HAND:
        if a=='00a55880': r='\n'.join(l.replace('CCharString, int>','CCharString, float>') if l.startswith('//') else l for l in r.split('\n'))
        s=r.replace('// Leaf: '+lf+'\n','// Leaf: '+c[0]+'\n',1); open(K+'src/%s.cpp'%a,'w').write(s); continue
    p=[x for x in ls if x.endswith('_%s.cpp'%a)][0]; h=subprocess.run(['git','show','HEAD:'+p],capture_output=True).stdout.decode().replace('\r\n','\n')
    top=[]; 
    for l in h.split('\n'):
        if l.startswith('//'): top.append(l)
        elif top and l.strip(): break
    P=[]; 
    for l in top[1:]:
        m=re.match(r'// ([A-Z][A-Za-z]*)( \([^)]*\))?:(?!:)',l)
        if m or l.strip()=='//': P.append([m[1] if m else '',[l]])
        elif P: P[-1][1].append(l)
    kept=[x for k,ll in P if k in KEEP and not (k=='Flags') for x in ll]
    fl=[x for k,ll in P if k=='Flags' for x in ll[:1]]
    body=re.sub(r'^// (Leaf|Flags):.*\n','',r,flags=re.M).strip('\n')+'\n'
    if a in TOP:   # not a template instance: HEAD's own title and facts
        s=(top[0] if not top[0].startswith('// Leaf') else top[1])+'\n// Leaf: %s\n'%c[0]+''.join(x+'\n' for x in fl+[y for y in kept if not y.startswith('// Leaf')])+'// Form: the shared headers instead of row-local models.\n'+re.sub(r'^//.*\n','',body[:0])+body
        open(K+'src/%s.cpp'%a,'w').write(s); continue
    inst=re.search(r'^template .*?;',body,re.M|re.S)[0]; fn=re.search(r'(\w+)(<[^()]*>)?\(',inst.replace('::','  ')); 
    q=re.search(r'template \S+(?: \S+)*? ?\*? ?(std::.*?)\((.*)\);',inst,re.S); name=(q[1] if q else inst); f=[k for k in sorted(D,key=len,reverse=True) if re.search(r'(^|:|\b)%s(?!\w)'%re.escape(k),name)]
    if not f: print('no title',a,name[:80]); f=['']; D['']='see below'
    f=f[0]
    if '::vector<' not in name: name=re.sub(r'<.*','',name.strip())+' for '+arg0(q[2] if q else '')
    for t,e in re.findall(r'^typedef (.*) (\w+);',body,re.M)*2:
        name=re.sub(r'\b%s\b'%e,lambda m:t,name)
    s='// %s -- STLport 4.6: %s\n// Leaf: %s\n'%(name.strip(),D[f],c[0])+''.join(x+'\n' for x in fl+kept)
    s+='// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.\n'+body
    for o,n in FIX:
        s=s.replace(o,n)
    s=re.sub(r'^// Identity: caller 006fc130 FableVector.*\n','// Identity: called by vector<pair<CCharString,float> >::_M_insert_overflow 0x006FC130.\n',s,flags=re.M)
    open(K+'src/%s.cpp'%a,'w').write(s)
