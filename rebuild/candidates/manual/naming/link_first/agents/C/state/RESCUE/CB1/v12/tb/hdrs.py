"""hdrs.py: per open table: the class header's switches, and for each own slot the home row: does it take the header, with which switches of that class"""
import os,sys,re
sys.path.insert(0,os.environ['L']+'/v12/tb')
import slots as Z, slotn as N
H=Z.H; C=Z.lib.cat(); INC=H+'/rebuild/include/'
def src(a): 
    try: return open(H+'/rebuild/src/compiled/'+C[a]['Source'],encoding='latin-1').read()
    except Exception: return ''
for l in open(Z.D+'who.txt'):
    m=re.match(r'([0-9a-f]{8}) (\S+)',l)
    if not m: continue
    t=int(m[1],16); td=Z.nm(Z.dw(Z.loc[t]+12)) if t in Z.loc else ''; p=[x for x in re.sub(r'^\.\?A[VU]|@@$','',td).split('@') if x]; h='engine/'+'_'.join(reversed(p))+'.h'; k=p[0]
    ex=os.path.exists(INC+h); tx=open(INC+h,encoding='latin-1').read() if ex else ''
    if not ex:
        alt=[x for x in os.listdir(INC+'engine') if x.endswith('_'+k+'.h') or x==k+'.h']; h='none' + (' (alt '+' '.join(alt)+')' if alt else '')
    b=Z.bases(t); bt=None; s=Z.slots(t)
    for x in b[1:]:
        if x[2]==0 and Z.cls.get(x[0],{}).get(0): bt=Z.slots(Z.cls[x[0]][0]); break
    m2=re.search(r'(class|struct)\s+'+re.escape(k)+r'\b[^;{]*\{',tx); print('%s %s  hdr %s  %s  dtor:%s'%(m[1],k,h,m2[0][:-1].strip() if m2 else '',' '.join(re.findall(r'virtual\s+~\w+|~\w+\([^)]*\)[^;\n]*',tx))[:80]))
    if len(s)>100: continue
    for i,v in enumerate(s):
        if v==0xbfea08 or (bt and i<len(bt) and bt[i]==v): continue
        a='%08x'%v; tt=src(a); n=N.leaf(a) or '-'; inc=ex and h in tt; sw=re.findall(r'^#define (FABLE_RETAIL_'+k.upper()+r'\w*)',tt,re.M); fn=re.match(r'\?(\w+)@',n)
        dec=bool(fn and re.search(r'virtual[^;\n]*\b'+re.escape(fn[1])+r'\s*\(',tx)); 
        if i==0 or n.startswith('??_G'): 
            if not n.startswith('??_G'): print('     %d %s made-up name'%(i,a))
            continue
        print('     %d %s %-30s %s %s %s'%(i,a,(fn[1] if fn else n)[:30],'declared' if dec else 'NOT-DECL','takes-hdr' if inc else 'local',' '.join(x.replace('FABLE_RETAIL_'+k.upper(),'~') for x in sw)))
