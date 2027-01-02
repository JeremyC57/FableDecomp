"""scan.py [OBJDIR] : the 905 pairs (RS4 COPIES_CAUSES, used, behaviour differs / not decided, without ED6's) in today's objects -> SCAN.tsv
found by name (hash of an unnamed namespace left out) or by any name that the tables bind to the home address (self_symbols, reloc_bindings, Leaf lines of the landed rows).
equal = bytes outside relocated fields and every relocation target the same as in Fable.exe at the home. Targets: name -> addresses of the tables; __real / ??_C constants and data with content in the object by content;
labels inside the function by offset; a name without an address is 'unknown', printed with the address Fable.exe uses. used: references followed from the row's own function through every section (EH funclets and class tables too; debug sections not)."""
import sys,os,csv; sys.path.insert(0,os.environ['KEEP']); from lib7 import *
OD=sys.argv[1] if len(sys.argv)>1 else L7+'w/used/obj'
T=collections.defaultdict(set); BY=collections.defaultdict(set); LEAF={}
def add(n,a): a=a.lower().replace('0x','').zfill(8); T[ah(n)].add(a); BY[a].add(ah(n))
for f,i,j in(('self_symbols',1,0),('reloc_bindings',0,1)):
    for l in open(W+'rebuild/oracles/%s.tsv'%f,encoding='latin1'):
        q=l.rstrip('\n').split('\t')
        if len(q)>1 and re.match(r'(0x)?[0-9a-fA-F]{8}$',q[j]): add(q[i],q[j]); 
        if f=='self_symbols' and len(q)>3 and not q[1] and q[2]=='LIBRARY_MATCH' and q[3]: add(q[3],q[0]); LEAF.setdefault(q[0].lower().replace('0x',''),ah(q[3])); continue      # library rows carry their name in the last column
        if len(q)>1 and f=='self_symbols': LEAF.setdefault(q[0].lower().replace('0x',''),ah(q[1]))
r=subprocess.run(['grep','-rhoE','--include=*.cpp','-H','^// Leaf: [^ ]+','rebuild/src/compiled'],cwd=W,capture_output=True,text=True,errors='replace').stdout
for l in r.splitlines():
    f,x=l.split(':// Leaf: ',1); a=f[-12:-4]; add(x.strip(),a); LEAF[a]=ah(x.strip())
if os.environ.get('KITNAMES'):        # the names that a built kit gives its rows
    for l in open(os.environ['KITNAMES']+'/SELF_SYMBOLS.tsv',encoding='latin1'):
        q=l.rstrip('\n').split('\t')
        if len(q)>1 and re.match(r'(0x)?[0-9a-fA-F]{8}$',q[0]): add(q[1],q[0]); LEAF[q[0].lower().replace('0x','')]=ah(q[1])
class Ob:
    def __init__(s,p):
        b=open(p,'rb').read(); m,ns,t,ps,nn,oh,ch=struct.unpack_from('<HHIIIHH',b,0); st=ps+18*nn; s.sy={}; s.sec={}; i=0; s.fn={}
        while i<nn:
            o=ps+18*i; x=b[o:o+8]; n=(x.rstrip(b'\0') if x[:4]!=b'\0\0\0\0' else b[st+struct.unpack_from('<I',x,4)[0]:].split(b'\0',1)[0]).decode('latin1'); v,sc,ty,c,ax=struct.unpack_from('<IhHBB',b,o+8); s.sy[i]=(n,v,sc,c); i+=1+ax
        for k in range(1,ns+1):
            q=20+40*(k-1); z,r,rr=struct.unpack_from('<III',b,q+16); nr=struct.unpack_from('<H',b,q+32)[0]; s.sec[k]=(b[q:q+8].rstrip(b'\0').decode('latin1'),b[r:r+z] if r else b'\0'*z,[struct.unpack_from('<IIH',b,rr+10*j) for j in range(nr)])
        for i,(n,v,sc,c) in s.sy.items():
            if sc>0 and s.sec[sc][0].startswith('.text') and c in(2,3) and not n.startswith(('.text','$')): s.fn.setdefault(ah(n),(sc,v,c))
        s.def_={n:(sc,v) for n,v,sc,c in s.sy.values() if sc>0}
    def code(s,f):
        sc,v,c=s.fn[f]; nm,d,R=s.sec[sc]; e=min([w for g,(s2,w,_) in s.fn.items() if s2==sc and w>v]+[len(d)]); return d[v:e],[(o-v,s.sy[i],t) for o,i,t in R if v<=o<e],sc,v
    def reach(s,f):
        a=s.fn[f][0]; seen={a:None}; q=[a]; by=collections.defaultdict(list)
        while q:
            k=q.pop(0)
            for o,i,t in s.sec[k][2]:
                n,v,sc,c=s.sy[i]
                if sc<=0 and ah(n) in s.fn: sc=s.fn[ah(n)][0]
                if sc>0 and sc!=k and not s.sec[sc][0].startswith('.debug'):
                    by[sc].append(k)
                    if sc not in seen: seen[sc]=k; q.append(sc)
        return seen
    def name(s,k): return next((n for n,(sc,v,c) in s.fn.items() if sc==k),s.sec[k][0]+' '+next((n for n,v,sc,c in s.sy.values() if sc==k and c==2),''))
def compare(o,f,home,seen=()):
    """(state, text): state equal / differs / unknown target"""
    d,R,sc,v=o.code(f); h=int(home,16); m=rd(h,len(d)); mk=set(); bad=[]; unk=[]; alias=[]
    for p,(n,w,s2,c),t in R:
        if p+4>len(d): continue
        mk|=set(range(p,p+4)); x=struct.unpack_from('<I',m,p)[0]; ad=struct.unpack_from('<I',d,p)[0]; to=(h+p+4+x-ad if t==20 else x-ad)&0xffffffff; z='%08x'%to; k=ah(n)
        if s2==sc:                                        # inside the function (jump table, label)
            if to+0!=h+w-v: bad.append('%x: label %s -> %s, Fable.exe %s'%(p,n[:20],'%08x'%(h+w-v),z))
            continue
        if z in T.get(k,()): continue
        if n in('__except_list',) : continue
        if s2>0 and o.sec[s2][0].startswith(('.rdata','.data')) and not o.sec[s2][2] and (c==3 or n.startswith(('__real','??_C@'))):
            e=min([y for _,y,s3,_ in o.sy.values() if s3==s2 and y>w]+[len(o.sec[s2][1])]); q=o.sec[s2][1][w:e]
            if rd(to,len(q))==q: continue
            bad.append('%x: data %s has other content at %s'%(p,n[:60],z)); continue
        if n.startswith(('__real','??_C@')): unk.append('%x %s at %s'%(p,n[:60],z)); continue
        if n.startswith('__ehhandler$'): continue            # the handler thunk of this function; its funclets are followed for 'used'
        if k in o.fn and not T.get(k) and o.fn[k][0]!=sc and (k,z) not in seen and len(rd(to,len(o.code(k)[0])))==len(o.code(k)[0]):   # a name without an address, defined in this object: its code against the function that Fable.exe calls here
            if compare(o,k,z,seen+((f,home),(k,z)))[0]=='equal': alias.append('%s = %s'%(n[:80],z)); continue
        (bad if T.get(k) else unk).append('%x: %s%s, Fable.exe %s %s'%(p,n[:110],' ('+'/'.join(sorted(T[k])[:2])+')' if T.get(k) else ' (no address)',z,(sorted(BY.get(z,['-']))[0])[:110]))
    df=[i for i in range(len(d)) if i not in mk and (i>=len(m) or d[i]!=m[i])]
    if df: return 'differs','first byte at %x, %d bytes differ'%(df[0],len(df))
    if bad: return 'differs','targets: '+' ; '.join(bad)
    if unk: return 'unknown','; '.join(unk)
    return 'equal',('equal under another name: '+' ; '.join(alias) if alias else '')
if __name__=='__main__':
    R=list(csv.DictReader(open(S+'/research/RS4/COPIES_CAUSES.tsv',encoding='latin1'),delimiter='\t',quoting=csv.QUOTE_NONE)); E6=set(open(K7+'used/ed6_rows.txt').read().split())
    U=[r for r in R if r['used_in_the_object']!='no' and r['behaviour']!='same' and r['row_with_the_copy'] not in E6 and r['retail_address']!='006e7b80']; out=[('home','row','function_RS4','RS4_behaviour','RS4_used','name_now','state','used_now','chain','copy_size','detail','RS4_proof')]; O={}
    for r in sorted(U,key=lambda r:(r['row_with_the_copy'],r['retail_address'])):
        a,h,f=r['row_with_the_copy'],r['retail_address'],ah(r['function']); p=OD+'/%s.obj'%a; b=[h,a,r['function'],r['behaviour'],r['used_in_the_object']]
        if not os.path.exists(p): out.append(b+['','no object','','','','','']); continue
        if a not in O: O={a:Ob(p)}
        o=O[a]; n=f if f in o.fn else next((x for x in BY.get(h,()) if x in o.fn),None)
        if not n: out.append(b+['','gone','','','','',(r.get('proof') or '')[:200]]); continue
        own=LEAF.get(a)
        if own not in o.fn: own=next((x for x,(k,v,c) in o.fn.items() if c==2 and len(o.code(x)[0])>=5 and compare(o,x,a)[0]!='differs'),None)
        st,tx=compare(o,n,h); us='no own function'; ch=''
        if own in o.fn:
            s=o.reach(own); k=o.fn[n][0]; us='no'
            if k in s:
                c=[]; j=k
                while j is not None: c.append(o.name(j)[:60]); j=s[j]
                us='by the row' if len(c)==2 else 'through others'; ch=' <- '.join(c[1:])
        out.append(b+[n if n!=f else 'same',st,us,ch,str(len(o.code(n)[0])),tx.replace('\t',' ')[:900],(r.get('proof') or '')[:200]])
    open(L7+'SCAN.tsv','w').write('\n'.join('\t'.join(str(c) for c in l) for l in out)+'\n'); c=collections.Counter((l[6],l[7]) for l in out[1:]); [print(n,*k) for k,n in c.most_common()]
