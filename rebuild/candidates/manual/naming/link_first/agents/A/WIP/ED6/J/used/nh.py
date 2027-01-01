"""nh.py k/n OUT : functions without an address that a row's own function reaches WITHOUT passing through a copy that has one (those run inside the emulator's comparison of that copy):
row, function, parent (own / function / data symbol), place in the parent, Fable.exe's address at that place (when the parent is the own function or a table whose address is known), size, masked hash, class of linkage"""
import sys,os,hashlib; X=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']); sys.path.insert(0,os.environ['KEEP']+'/used'); import scan; from scan import *
k,n=map(int,X[0].split('/')); A=S+'/lanes/LK2/lp5/obj/'; B=L7+'w/used/obj/'; D_=L7+'del/o/'; GOOD=set(open(L7+'good.txt').read().split()); dl=set(x[:8] for x in os.listdir(D_)); out=open(X[1],'w',encoding='latin1'); cn=collections.Counter(); new=GOOD
def eqn(o,f,z):
    d,R,_,_=o.code(f); m=rd(int(z,16),len(d)); mk={p+i for p,_,_ in R for i in range(4)}; return len(m)==len(d) and all(d[i]==m[i] for i in range(len(d)) if i not in mk)
SK=('$L','$T','__ehhandler$','__unwindfunclet$','__catch$','__tryblocktable$','__unwindtable$','__ehfuncinfo$','__catchsym$','__TI','__CT','__sehtable')
UN={l.split('\t')[0]:l.split('\t')[1].split() for l in open(L7+'unit.tsv')}
def un(a):
    while len(UN.get(a,()))==1: a=UN[a][0]      # a thin row stands in the object of the row it includes
    return a
for a in (open(X[2]).read().split() if len(X)>2 else sorted(set(x[:8] for x in os.listdir(A))|new))[k::n]:
    own=LEAF.get(a)
    try: b=un(a); o=Ob((D_ if b in dl else B if b in new else A)+b+'.obj')
    except Exception as x: cn['unreadable']+=1; continue
    if own not in o.fn: own=next((x for x,(s_,v,c) in o.fn.items() if c==2 and len(o.code(x)[0])>=5 and compare(o,x,a)[0]!='differs'),None)
    if own is None: own=next((x for x,(s_,v,c) in sorted(o.fn.items(),key=lambda y:-len(o.code(y[0])[0])) if len(o.code(x)[0])>=5 and compare(o,x,a)[0]!='differs'),None)
    if own is None: cn['no own function']+=1; out.write(a+'\tNO OWN\n'); continue
    s0=o.fn[own][0]; seen={s0}; q=[(s0,int(a,16),own)]
    # address of a section in Fable.exe, where known
    while q:
        sc,ad,who=q.pop(0); nm,d,R=o.sec[sc]
        v0=o.fn[own][1] if sc==s0 else 0
        for p,i,t in R:
            g,v,s2,c=o.sy[i]
            if s2<=0 and ah(g) in o.fn: s2,v=o.fn[ah(g)][0],o.fn[ah(g)][1]
            if s2<=0 or s2==sc or s2 in seen or o.sec[s2][0].startswith('.debug'): continue
            to=None
            if ad is not None and p+4<=len(d):
                x=rd(ad-v0+p,4)
                if len(x)==4:
                    x=struct.unpack('<I',x)[0]; dd=struct.unpack_from('<I',d,p)[0]; to=((ad-v0+p+4+x) if t==20 else x-dd)&0xffffffff
                    if not 0x401000<=to<0x1c00000: to=None
            if to is None and len(T.get(ah(g),()))==1: to=int(next(iter(T[ah(g)])),16)
            f=next((z for z,(sx,w,cx) in o.fn.items() if sx==s2 and w==v),None) if o.sec[s2][0].startswith('.text') else None
            if f is not None:
                if T.get(f):                                # a copy with an address: its own comparison covers what it calls; with DEEP=1 followed too, from its home
                    if os.environ.get('DEEP') and not g.startswith(SK):
                        H=sorted(T[f]); z='%08x'%to if to and '%08x'%to in H else H[0]; L=len(o.code(f)[0])
                        seen.add(s2); q.append((s2,int(z,16) if compare(o,f,z)[0]!='differs' or eqn(o,f,z) else None,'['+z+']'+f))
                    continue
                if not g.startswith(SK): 
                    seen.add(s2); code,rl,_,_=o.code(f); m=bytearray(code)
                    for p2,_,_ in rl: m[p2:p2+4]=bytes(len(m[p2:p2+4]))
                    st='?'
                    if to is not None: st=compare(o,f,'%08x'%to)[0]
                    cn['found '+st]+=1; out.write('\t'.join((a,f,'own' if sc==s0 else who,'%x'%p,'%08x'%to if to else '',st,str(len(code)),hashlib.sha1(bytes(m)).hexdigest()[:10],nm,str(o.fn[f][2])))+'\n')
                    q.append((s2,to if st=='equal' else None,f)); continue
            seen.add(s2); q.append((s2,to,g))
print(cn)
