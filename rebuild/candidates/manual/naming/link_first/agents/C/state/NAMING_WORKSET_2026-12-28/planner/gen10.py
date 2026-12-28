"""gen10.py: struct X_Methods : X { one or two declarations } -- a stand-in derived from the shared class because its header lacks the declaration. The declaration goes into the header behind a new switch (off by
default: FABLE_RETAIL_<CLASS>_<MEMBER>_DECL, or a switch that is there already), the stand-in goes. Header texts: auto_hdr/inc_AUTO/ (merge_hdr.py takes them like any inc_* folder)."""
from gen8 import *
from gen8 import _u
HBL=BD+'hblocks.pkl';BLK=pickle.load(open(HBL,'rb')) if os.path.exists(HBL) else {}                   # (header, switch) -> (class, block text)
def classes(b,C_):
    """closing braces of the definitions of class C_ in the blanked text b"""
    o=[]
    for m in re.finditer(r'(?m)^[ \t]*(?:class|struct)\s+%s\b[^;{(]*\{'%re.escape(C_),b):
        j=blk(b,m.end()-1)
        if j:o.append(j)
    return o
def blank(x):return re.sub(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"',lambda m:re.sub(r'[^\n]',' ',m[0]),x,flags=re.S)
def addblock(t,C_,block):
    b=blank(t);J=classes(b,C_)
    if not J:return None
    for j in reversed(J):
        k=t.rfind('\n',0,j)+1
        if t[k:j].strip():return None
        t=t[:k]+block+t[k:]
    return t
def hdr_of(C_,t0):
    for p in('engine/','libpk/'):
        if os.path.exists(INC+p+C_+'.h'):return p+C_+'.h'
    for h in re.findall(r'(?m)^#include "((?:engine|libpk)/[^"]+)"',t0):
        if os.path.exists(INC+h) and classes(blank(Q.rd(INC+h).replace('\r\n','\n')),C_):return h
def sw_there(h,C_,fn):
    """a switch of the header under which fn is declared already"""
    t=Q.rd(INC+h).replace('\r\n','\n');st=[];o=[]
    for l in t.split('\n'):
        m=re.match(r'\s*#\s*(\w+)(.*)',l)
        if m:
            if m[1] in('if','ifdef','ifndef'):st.append(m[2].strip() if m[1]=='ifdef' else None)
            elif m[1] in('elif','else') and st:st[-1]=None
            elif m[1]=='endif' and st:st.pop()
        elif re.search(r'(?<![\w.>:])%s\s*\('%re.escape(fn),l.split('//')[0]) and st and st[-1] and re.match(r'FABLE_RETAIL_\w+$',st[-1]):o.append(st[-1])
    return list(dict.fromkeys(o))
def main():
    H=how();F=[f for f in H if '/src/' in f and Q.fa(f) and current(f)[0] is not None];R=run({Q.fa(f):current(f)[0] for f in F},FL={Q.fa(f):current(f)[2] for f in F},say='state');W={};n=collections.Counter();CD={}
    for f in F:
        a=Q.fa(f);r=R.get(a)
        if not isinstance(r,dict) or r['own']=='DIFFERENT':continue
        w=[(r['ownname'],DEC[a],a)] if a in DEC and r['ownname'] and not good(a,r) else []
        W[f]=[q for q in dict.fromkeys(w+[(sn,DEC[x],x) for x,sn in misfit(r) if x in DEC]) if q[0][:1]=='?' and q[1][:1]=='?']
    und([z for w in W.values() for q in w for z in q[:2]]);new={}
    for f,w in W.items():
        a=Q.fa(f);t0=current(f)[0];G=collections.defaultdict(list)
        for sn,R_,x in w:
            s,q=scope(toks(sn)),scope(toks(R_))
            if s and q and s[1] and q[1] and s[1][0]!=q[1][0]:G[s[1][0],q[1][0]].append((s[0],q[0],R_,x))
        alls=None;alt=None;nm=[]
        for (S,C_),ms in G.items():
            b=bare(t0);m=re.search(r'(?m)^[ \t]*(?:struct|class)\s+%s\s*(?::\s*(?:public\s+)?((?:\w+::)*\w+)\s*)?\{'%re.escape(S),b)
            if not m:n['stand-in without a definition in the file']+=1;continue
            if m[1] and m[1].split('::')[-1]!=C_ and not re.search(r'\bclass\s+%s\b|"engine/%s.h"'%(C_,C_),t0):n['derived from another class']+=1;continue
            j=blk(b,m.end()-1);k=b.find(';',j) if j else -1;body=b[m.end():j] if j else ''
            if j is None or k<0:continue
            dl=[q for q in re.sub(r'\b(public|protected|private)\s*:','',body).split(';') if q.strip()]
            if any('(' not in q or 'virtual' in q or '{' in q for q in dl):n['stand-in has more than declarations']+=1;continue
            h=hdr_of(C_,t0)
            if not h or h in Q.KITHDR:n['no header']+=1;continue
            ht=Q.rd(INC+h).replace('\r\n','\n')
            if not classes(blank(ht),C_):n['class not defined in its header']+=1;continue
            fns={re.search(r'(\w+)\s*\(',q)[1] for q in dl if re.search(r'(\w+)\s*\(',q)};done={q[0] for q in ms}
            if not fns<=done:n['a declaration without a decided name']+=1;continue
            sw=[];ok=True
            for sf,rf,R_,x in ms:
                P=proto(R_)
                if not P or not re.match(r'\w+$',rf):ok=False;break
                acc,st,cc,ret,ps,con=P;have=sw_there(h,C_,rf);z='FABLE_RETAIL_%s_%s_DECL'%(C_.upper(),rf.upper())
                q=next((d for d in dl if re.search(r'\b%s\s*\('%sf,d)),None);old=splitp(q[q.index('(')+1:q.rindex(')')]) if q else [];old=[] if old==['void'] else old
                pn=[names(o) if len(re.findall(r'\w+',re.sub(r'\b(const|unsigned|class|struct|enum)\b','',o)))>1 else '' for o in old] if len(old)==len(ps) else ['']*len(ps)
                def hs(y):return re.sub(r'\b(class|struct|enum) ([\w:]+)',lambda m:m[0] if '::' not in m[2] and not re.search(r'\b(?:class|struct|enum)\s+%s\b[^;]*\{'%m[2],ht) else m[2],y)
                dc='%s%s%s(%s)%s;'%('static ' if (st or '').strip()=='static' else '',style2(hs(ret))+' ' if ret else '',('FABLE_FASTCALL ' if cc=='__fastcall' else '')+rf,', '.join((style2(hs(p))+' '+u_).strip() for p,u_ in zip(ps,pn)),' const' if con else '')
                block='#ifdef %s\n    // Retail opt-in (row 0x%s): declaration of 0x%s only, under its decided name and types; off by default, no layout change.\n%s:\n    %s   // 0x%s\n#endif\n'%(z,a.upper(),x.upper(),acc or 'public',dc,x.upper())
                sw.append((have[0] if have else z,z));new.setdefault((h,z),(C_,block))
            if not ok:n['type not read']+=1;continue
            def mk_(t,de):
                b=bare(t);m=re.search(r'(?m)^[ \t]*(?:struct|class)\s+%s\s*(?::\s*(?:public\s+)?((?:\w+::)*\w+)\s*)?\{'%re.escape(S),b)
                if not m:return None
                j=blk(b,m.end()-1);k=b.find(';',j);e=t.find('\n',k);t=t[:m.start()]+t[(e+1 if e>=0 else len(t)):]
                M={S:C_};M.update({sf:rf for sf,rf,_,_ in ms if sf!=rf});t=apply_(t,M,{},None,None,None)
                for sf,rf,R_,x in ms:
                    if x==a:
                        q=redecl(t,rf,proto(R_));v=q and body_(q,rf,proto([s_ for s_,r_,x_ in w if x_==a][0]),proto(R_));t=v or q or t
                        t=re.sub(r'(?<=\n)([^\n;{}]*)\bstatic ([^\n;{}]*\b%s::%s\b)'%(C_,rf),r'\1\2',t)
                L=t.split('\n');k=next((q for q,l in enumerate(L) if re.match(r'\s*#',l)),next((q for q,l in enumerate(L) if not l.startswith('//')),0));D_=['#define '+z for z in dict.fromkeys(de) if '#define '+z not in t]
                if '"%s"'%h not in t:D_+=['#include "%s"'%h]
                return '\n'.join(L[:k]+D_+L[k:])
            z=mk_(alls or t0,[y[0] for y in sw])
            z2=mk_(alt or t0,[y[1] for y in sw]);alt=z2 or alt
            if z:alls=z;nm.append('%s -> %s of %s (%s)'%(S,C_,h,', '.join(y[0] for y in sw)));n['stand-ins']+=1
        if alls and braces(alls)==0:
            if a in DEC:alls=re.sub(r'(?m)^// Leaf:[ \t]*\S+',lambda m:'// Leaf: '+DEC[a],alls,count=1) if LEAF.search(alls) else leafline(f,alls)
            CD[f]=[('; '.join(nm)[:260],alls)]
            if alt and alt!=alls and braces(alt)==0:CD[f].append(('; '.join(nm)[:220]+' (new switches)',re.sub(r'(?m)^// Leaf:[ \t]*\S+',lambda m:'// Leaf: '+DEC[a],alt,count=1) if a in DEC and LEAF.search(alt) else leafline(f,alt)))
            for z_ in range(len(CD[f])):
                v=argsall(CD[f][z_][1],w)
                if v and v!=CD[f][z_][1]:CD[f].append((CD[f][z_][0]+', arguments follow',v))
    print(len(CD),'files',n,len(new),'new switches',flush=True);return H,CD,new
def argsall(t,w):
    for sn,R_,x in w:
        y=scope(toks(R_));p0,p1=proto(sn),proto(R_)
        if y and p0 and p1 and re.match(r'\w+$',y[0]) and len(p0[4])==len(p1[4]):t=args(t,y[0],p0[4],p1[4]) or t
    return t
def style2(q):
    q=re.sub(r'^((?:class |struct |enum )?[\w:]+(?:<.*>)?(?: \w+)?) const\b',r'const \1',q);return re.sub(r' ([*&])',r'\1',q)
def body_(t,fn,p0,p1):
    return body(t,fn,p0[4],p1[4]) if p0 and p1 and len(p0[4])==len(p1[4]) else None
def writehdr(new):
    """the switches go into the finished headers of eng/ (off by default: nothing else changes)"""
    H_=collections.defaultdict(list);bad=set()
    for (h,z),(C_,bl) in new.items():H_[h].append((z,C_,bl))
    for h,v in H_.items():
        t=Q.rd(INC+h).replace('\r\n','\n')
        for z,C_,bl in v:
            if z in t:continue
            y=addblock(t,C_,bl)
            if y:t=y
            else:bad.add(z)
        p=INC+h
        if os.path.lexists(p):os.remove(p)
        Q.wr(p,t)
    return bad
def keep():
    """auto_hdr/inc_AUTO/: today's header with the switches that a kept text uses"""
    shutil.rmtree(ORD+'auto_hdr',ignore_errors=True);U=set();n=0
    for f,b in B_.items():
        r=ready(f)
        if r is not None and b['pre']==md(r):U|=set(re.findall(r'FABLE_RETAIL_\w+_DECL\b',b['text']))
    G=collections.defaultdict(list)
    for (h,z),(C_,bl) in BLK.items():
        if z in U:G[h].append((C_,bl,z))
    for h,v in G.items():
        t=(Q.wt('rebuild/include/'+h) or '').replace('\r\n','\n')
        for C_,bl,z in v:
            y=addblock(t,C_,bl) if z not in t else t
            if y:t=y;n+=1
            else:print('NOT PLACED',h,z)
        Q.wr(ORD+'auto_hdr/inc_AUTO/'+h,t)
    print('auto_hdr:',len(G),'headers,',n,'switches',flush=True)
if __name__=='__main__':
    putsrc();writehdr(BLK);H,CD,new=main();bad=writehdr(new);print('not placed',bad);BLK.update({k:v for k,v in new.items() if k[1] not in bad});pickle.dump(BLK,open(HBL,'wb'))
    L=improve(CD,H,'stand-ins of shared classes',4);pickle.dump(dict(L),open(BD+'log10.pkl','wb'));keep();tally(H)
