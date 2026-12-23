"""fnrow.py <from> <to> | <addr>..: landed virtual functions under a stand-in name or signature: class and signature as FableWin.pdb declares them, body kept.
rowfix2's machinery (shared base, proven virtual functions, pads), cl decides. work/fn/<addr>.pkl"""
import os,sys,re,pickle
import ren,rowfix2 as F,clp,ct,edit,virt
R=F.R; db,tr,slf,fin,lines,d,tabs=ren.load(); V=F.V
LIST=sorted((a for a in d if not d[a][1].startswith(('??_G','??_E'))),key=lambda a:-len(tabs[a]))
def parse(n):
    m=re.match(r'\?(\w+)@((?:[^@?]\w*@|\?A0x\w+@)*)@',n)
    if m: 
        c=[x for x in m.group(2).split('@') if x and not x.startswith('?A0x')]; return m.group(1),'::'.join(reversed(c))
    m=re.match(r'_(\w+)$',n); return (m.group(1),'') if m else (None,None)
def defn(t,name,cls):
    """(start, '(' , ')', '{', '}') of the definition"""
    s=edit.strip(t); best=None
    for m in re.finditer((r'(?:\w+::)*'+re.escape(cls.split('::')[-1])+r'\s*::\s*' if cls else r'(?<![\w:~])')+re.escape(name)+r'\s*\(',s):
        o=m.end()-1; dd=0
        for i in range(o,len(s)):
            dd+=s[i]=='('; dd-=s[i]==')'
            if dd==0: break
        k=re.match(r'\s*(const)?\s*\{',s[i+1:])
        if not k: continue
        b=i+k.end(); dd=0
        for j in range(b,len(s)):
            dd+=s[j]=='{'; dd-=s[j]=='}'
            if dd==0: break
        st=max(s.rfind(';',0,m.start()),s.rfind('}',0,m.start()),s.rfind('{',0,m.start()),max([x.end()-1 for x in re.finditer(r'^[ \t]*#[^\n]*\n',t[:m.start()],re.M)]+[-1]),max([x.end()-1 for x in re.finditer(r'//[^\n]*\n',t[:m.start()])]+[-1]))+1
        best=(st,o,i,b,j)
    return best
def pname(p):
    p=p.split('=')[0].strip(); m=re.search(r'(\w+)\s*(\[[^\]]*\])?$',p)
    if not m or m.group(1) in('int','long','char','bool','float','void','unsigned','short','double','const') or not re.search(r'[\s*&]'+m.group(1)+r'\s*(\[|$)',p): return None
    return m.group(1)
def build(a):
    old,new,_=d[a]; on,oc=parse(old); nn,X=parse(new)
    if not nn or not X or on is None: return []
    t=open(ct.path(a),encoding='utf-8',errors='surrogateescape',newline='').read().replace('\r\n','\n'); x=X.split('::')[-1]
    D=defn(t,on,oc)
    if not D and oc:                                          # body inside the class
        return []
    if not D: return []
    ms=[m for m in (V.rec(X) or [0,[]])[1] if m['name']==nn and m['prop'] not in('static',)]
    st,o,c,b,e=D; al=[z for z in edit.split(t[o+1:c]) if z.strip() and z.strip()!='void']; body=t[b:e+1]; qc=oc
    if not oc:                                                # free function: first argument is the object, second edx
        f=al.pop(0) if al else ''; sn=pname(f)
        if al and re.match(r'\s*(int|unsigned|long|void\s*\*)\s*(\w*|/\*.*\*/)\s*$',al[0]) and '__fastcall' in t[st:o] and not (pname(al[0]) and re.search(r'\b'+pname(al[0])+r'\b',body)) and len(al)>0: al.pop(0)
        qc=re.sub(r'\b(const|struct|class|void)\b|[*&]','',f).strip() ; w=re.match(r'[\w:]+',qc); qc=w.group(0) if w else ''
        if sn and re.match(r'[\w:]+$',sn) and not re.match(r'\s*(const\s+)?[\w:]+\s*$',f): 
            if qc and ('*' in f): body=re.sub(r'\b'+sn+r'\b','this',body)
            else: body=re.sub(r'\b'+sn+r'\b','this',body)
        if qc.startswith('C') is False or sn==qc: qc=qc if edit.find(t,qc) and qc else ''
    out=[]
    for m in ms:
        pa=edit.split(m['key'][1]) if m['key'][1] else []; bd=body; ps=[]
        if len(pa)!=len(al):
            if not al or all(pname(q) is None for q in al): al2=['']*len(pa)
            elif len(al)<len(pa): al2=al+['']*(len(pa)-len(al))
            else: continue
        else: al2=al
        for i,(p,q) in enumerate(zip(pa,al2)):
            p=p.strip(); n=pname(q); ref=p.endswith('&'); oldptr='*' in q; oldref='&' in q
            if n and ref and oldptr:
                bd=re.sub(r'\*\s*'+n+r'\b(?!\s*->)',n,bd); bd=re.sub(r'\b'+n+r'\s*->',n+'.',bd); bd=re.sub(r'(?<![&.\w>])\b'+n+r'\b(?!\s*\.)','&'+n,bd) if not re.search(r'&\s*'+n+r'\b',bd) else bd
            if '(__fastcall *)' in p: ps.append(p.replace('*)','*%s)'%(n or 'a%d'%i),1))
            else: ps.append(p+(' '+n if n else ''))
        ret=m['text'].split(nn+'(')[0].strip()
        mb=' const' if m['key'][2] else ''
        y=t; hd='%s %s::%s(%s)%s\n'%(ret,x,nn,', '.join(ps),mb)
        ns=X.split('::')[:-1]; inns=bool(re.search(r'namespace\s+'+(ns[-1] if ns else '@')+r'\s*\{',edit.strip(t[:st]))) and edit.strip(t[:st]).count('{')>edit.strip(t[:st]).count('}')
        fn=('\n' if t[st-1:st]!='\n' else '')+hd+bd+('\n' if t[e+1:e+2]!='\n' else '')
        if ns and not inns: fn=''.join('namespace %s {\n'%z for z in ns)+fn+'\n'+'}'*len(ns)
        cq=qc.split('::')[-1] if qc else ''
        f=edit.find(y[:st],cq) if cq else None
        if f and '::' not in cq:
            y=y[:st]+fn+y[e+1:]; A,O,E=f; q=y.find(';',E)+1
            cd=y[A:q]
            # drop the old declaration of the function
            s0,it=edit.items(cd,cd.index('{'),cd.rindex('}'))
            for z in reversed(it):
                if z[0]=='member' and edit.fname(s0[z[1]:z[2]])==on: cd=cd[:z[1]]+cd[z[2]:]
            if cq!=x:
                if edit.find(y,x): pass
                cd=re.sub(r'\b'+cq+r'\b',x,cd)
            ci=bool(ns) and edit.strip(y[:A]).count('{')>edit.strip(y[:A]).count('}')
            if ns and not ci: cd=''.join('namespace %s { '%z for z in ns)+'\n'+cd+'\n'+'}'*len(ns)
            y=y[:A]+cd+y[q:]
            if cq!=x: y=re.sub(r'(?<![\w@?])'+cq+r'(?![\w@])',x,y)
        else:
            cd='class %s {\n};\n'%x
            if ns: cd=''.join('namespace %s {\n'%z for z in ns)+cd+'}'*len(ns)+'\n'
            y=y[:st]+cd+fn+y[e+1:]
        y=re.sub(r'^//\s*Leaf\s*:.*$','// Leaf: '+new,y,flags=re.M) if re.search(r'^//\s*Leaf\s*:',y,re.M) else '// Leaf: '+new+'\n'+y
        out.append(y)
        # the row sees the class whole from its shared header
    return out
class NR(F.Row):
    def __init__(s,a,src,X):
        s.seen={}; s.o=a; s.src=src; s.crlf=False; s.leaf=d[a][1]; s.ds={X:(X,None)}; s.ncl=0; s.cl=None; s.e0=[]
def make(a):
    X=parse(d[a][1])[1]; tried=[]
    if not X or F.V.rec(X) is None: return dict(ok=False,tried=['no class record for '+str(X)])
    B=build(a)
    if not B: return dict(ok=False,tried=['definition not found or in the class body'])
    oj,ot=clp.judge,clp.tabjudge
    try:
        clp.judge=lambda o,x,tag='new',inc=(R+'ov',),new=None,tj=False: oj(o,x,'fn',inc,d[a][1]); clp.tabjudge=lambda o,tb: clp.anytab(tb)
        for src in B:
            for place,pad,own,al in (('after',0,0,0),('top',0,0,0),('after',0,1,1),('after',1,0,0)):
                try: ok,x,why,no=F.attempt(NR(a,src,X),place,pad,own,al)
                except Exception as ex: ok,x,why,no=False,None,'script %r'%ex,[]
                if ok: return dict(ok=True,how='definition respelled',text=x,notes=no)
                tried.append((why[:300]))
    finally: clp.judge,clp.tabjudge=oj,ot
    return dict(ok=False,tried=tried,src=B[0])
if __name__=='__main__':
    os.makedirs(R+'fn',exist_ok=True); k=0
    L=LIST[int(sys.argv[1]):int(sys.argv[2])] if len(sys.argv)==3 and len(sys.argv[1])<8 else sys.argv[1:]
    for a in L:
        try: z=make(a)
        except Exception as ex: z=dict(ok=False,tried=['script %r'%ex])
        pickle.dump(z,open(R+'fn/'+a+'.pkl','wb')); k+=z['ok']
        if len(L)<20: print(a,d[a][:2],z['ok'],z.get('tried',''),len(tabs[a]))
    print(sys.argv[1],k,len(L),flush=True)
