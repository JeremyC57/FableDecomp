"""pp.py ADDR... | --list FILE : preprocess a row (gcc -E, text only) and record every function DEFINITION it sees:
 scope, name, params, body tokens, specifiers, file:line, optimize pragma in force. Cache tmp/defs/<addr>.pkl."""
import re,sys,os,json,subprocess,pickle,time
S=os.environ['S'];W=S+'/wt_research';D=S+'/research/C6';cat=json.load(open(D+'/tmp/cat.json'))
OUT=D+'/tmp/defs';os.makedirs(OUT,exist_ok=True)
INC=[W+'/rebuild/include',S+'/wine/vc71rtm/include']
DEF='-D_MSC_VER=1310 -D_WIN32 -D_M_IX86=600 -D_INTEGRAL_MAX_BITS=64 -D_USE_ANSI_CPP'.split()
TOK=re.compile(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|[A-Za-z_]\w*|\d[\w.]*|::|->\*?|<<=|>>=|<<|<=|>=|==|!=|&&|\|\||\+\+|--|[-+*/%&|^]=|\.\.\.|[^\s]')
def pre(a,overlay=(),src=None):
    p=W+'/rebuild/src/compiled/'+cat[a]['Source']
    if src is None: src=open(p,encoding='utf-8',errors='replace').read()
    src=src.replace('__thiscall','__fastcall')
    f=D+'/tmp/pp_%s.cpp'%a; open(f,'w').write('#line 1 "ROW"\n'+src)
    ex=[x.replace('/D','-D',1) for x in cat[a]['CompilerFlags'].split() if x.startswith('/D')]
    r=subprocess.run(['gcc','-E','-undef','-nostdinc','-x','c++','-w']+DEF+ex+['-iquote',os.path.dirname(p)]+sum([['-I',x] for x in list(overlay)+INC],[])+[f],capture_output=True,text=True,errors='replace')
    os.unlink(f); return r.stdout,r.stderr
E0={'s':None,'t':None,'y':None,'g':None}
def parse(txt):
    toks=[];file='';line=0;O=dict(E0);idepth=None
    for l in txt.split('\n'):
        if l.startswith('#'):
            m=re.match(r'# (\d+) "([^"]*)"',l)
            if m: line=int(m[1])-1;file=m[2]
            else:
                line+=1
                m=re.match(r'#\s*pragma\s+optimize\s*\(\s*"(\w*)"\s*,\s*(on|off)',l)
                if m:
                    if m[1]=='': O=dict(E0)
                    else:
                        O=dict(O)
                        for c in m[1]:
                            O[c]=m[2]
                            if c=='s' and m[2]=='on': O['t']=None
                            if c=='t' and m[2]=='on': O['s']=None
                m=re.match(r'#\s*pragma\s+inline_depth\s*\(\s*(\d*)',l)
                if m: idepth=m[1] or None
            continue
        line+=1
        st=(file,line,tuple(sorted((k,v) for k,v in O.items() if v)),idepth)
        for t in TOK.findall(l): toks.append((t,st))
    parse.end=tuple(sorted((k,v) for k,v in O.items() if v))
    n=len(toks); out=[];classes=[];scope=[];start=0;i=0
    # matching brackets once
    mt={};st=[]
    for q,(t,_) in enumerate(toks):
        if t=='{': st.append(q)
        elif t=='}' and st: mt[st.pop()]=q
    def back(h,q,o,c):   # h[q]==c -> index of matching o
        d=0
        while q>=0:
            if h[q]==c:d+=1
            elif h[q]==o:
                d-=1
                if d==0:return q
            q-=1
        return -1
    def fwd(h,q,o,c):
        d=0
        while q<len(h):
            if h[q]==o:d+=1
            elif h[q]==c:
                d-=1
                if d==0:return q
            q+=1
        return len(h)-1
    while i<n:
        t=toks[i][0]
        if t=='{':
            h=[x[0] for x in toks[start:i]]; info=toks[start][1]
            tpl=''
            while h and h[0]=='template':
                k=fwd(h,1,'<','>') if len(h)>1 and h[1]=='<' else 0
                tpl+=' '.join(h[:k+1]); h=h[k+1:]
            e=mt.get(i,n-1); kind='skip'; nm=''
            hs=[];q=0
            while q<len(h):
                if h[q] in('__declspec','__pragma') and q+1<len(h): q=fwd(h,q+1,'(',')')+1; continue
                hs.append(h[q]);q+=1
            if h[:1]==['namespace']: kind='ns';nm=h[1] if len(h)>1 else '<anon>'
            elif h[:1]==['extern'] and len(h)==2: kind='ns'
            elif not hs or 'enum' in hs[:2]: kind='skip'
            elif any(x in('class','struct','union') for x in hs) and '(' not in hs and '=' not in hs:
                kind='cls'; k=min(hs.index(x) for x in('class','struct','union') if x in hs); r=hs[k+1:]
                nm=r[0] if r else '<anon>';spec=''
                if len(r)>1 and r[1]=='<': q=fwd(r,1,'<','>'); spec=' '.join(r[1:q+1]); r=[nm]+r[q+1:]
                bases=' '.join(r[r.index(':')+1:]) if ':' in r else ''
                classes.append(dict(scope='::'.join(x for x in scope if x),name=nm,spec=spec,tpl=tpl,bases=bases,file=info[0],line=info[1],body=' '.join(x[0] for x in toks[i:e+1]),opt=toks[i][1][2]))
            elif '(' in hs: kind='fn'
            if kind in('ns','cls'):
                scope.append(nm); i+=1;start=i;continue
            if kind=='fn':
                k=0
                if 'operator' in hs and hs.index('operator')<hs.index('('):
                    q=hs.index('operator'); k=q+1
                    if hs[k]=='(' : k+=2
                    else:
                        while k<len(hs) and hs[k]!='(' : k+=1
                    nm='operator'+(' ' if re.match(r'\w',hs[q+1]) else '')+' '.join(hs[q+1:k]) if hs[q+1]!='(' else 'operator()'
                else:
                    k=hs.index('('); q=k-1
                    if q>=0 and hs[q]=='>': q=back(hs,q,'<','>')-1
                    nm=hs[q] if q>=0 else ''
                z=q-1
                if z>=0 and hs[z]=='~': nm='~'+nm;z-=1
                qual=[]
                while z>0 and hs[z]=='::':
                    z-=1;sp=''
                    if hs[z]=='>':
                        zz=back(hs,z,'<','>'); sp=' '.join(hs[zz:z+1]); z=zz-1
                    if z<0:break
                    qual.insert(0,hs[z]+sp);z-=1
                x=fwd(hs,k,'(',')')
                out.append(dict(scope=[y for y in scope if y]+qual,name=nm,forceinline='__forceinline' in h,noinline='noinline' in h,pre=' '.join(hs[:max(z+1,0)]),params=' '.join(hs[k:x+1]),tail=' '.join(hs[x+1:]),tpl=tpl,body=' '.join(y[0] for y in toks[i:e+1]),file=info[0],line=info[1],opt=toks[i][1][2],idepth=toks[i][1][3]))
            i=e+1
            if kind=='skip':
                while i<n and toks[i][0] not in(';','{','}'): i+=1
                if i<n and toks[i][0]==';': i+=1
            start=i;continue
        if t=='}':
            if scope: scope.pop()
            i+=1;start=i;continue
        if t==';': i+=1;start=i;continue
        if t==':' and i-1==start and toks[start][0] in('public','private','protected'): i+=1;start=i;continue
        i+=1
    return out,classes
def get(a,force=False):
    f=OUT+'/%s.pkl'%a
    if os.path.exists(f) and not force: return pickle.load(open(f,'rb'))
    t,e=pre(a); r=parse(t); r=dict(defs=r[0],classes=r[1],err=e[:300],end=parse.end); pickle.dump(r,open(f,'wb')); return r
if __name__=='__main__':
    L=[l.split()[0] for l in open(sys.argv[2])] if sys.argv[1]=='--list' else sys.argv[1:]
    t0=time.time();lim=float(os.environ.get('LIM','55'));k=0
    for a in L:
        if a in cat and not os.path.exists(OUT+'/%s.pkl'%a):
            get(a);k+=1
            if time.time()-t0>lim: break
    print(k,'done',sum(not os.path.exists(OUT+'/%s.pkl'%a) for a in L),'left',round(time.time()-t0))
