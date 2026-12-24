"""apply_c6.py ROW...: apply C6 patches (LOCAL_DECL, ctor text, STL_OPTIN); every added define / declaration names its landed row"""
import os,re,sys,subprocess,collections
sys.path[:0]=[os.environ['LT']+'/naming_batch',os.path.dirname(os.path.abspath(__file__))]
import lbfix,flagline,census_pairs
L=os.environ['L'];W=os.environ['W'];P=os.environ['PL']+'/C6'
E=collections.defaultdict(list)
for l in open(P+'/EDITS.tsv'):
    q=l.rstrip('\n').split('\t'); m=re.match(r'diffs/([0-9a-f]{8})\.diff',q[3]) if len(q)>5 else None
    if m: E[m.group(1)].append(q)
def short(s):
    m=re.match(r'\?\?\$(\w+)@',s)
    if m: return 'std::'+m.group(1)
    m=re.match(r'\?\?_G(\w+)@',s)
    if m: return m.group(1)+' deleting destructor'
    m=re.match(r'\?\?([01ARH4M])(?:\?\$)?(\w+)@',s)
    if m:
        c=m.group(2); return {'0':'%s::%s'%(c,c),'1':'%s::~%s'%(c,c),'A':c+'::operator[]','R':c+'::operator()','4':c+'::operator=','M':c+'::operator<','H':c+'::operator+'}[m.group(1)]
    m=re.match(r'\?(\w+)@(?:\?\$)?(\w+)@',s); return m.group(2)+'::'+m.group(1)
def items(a,pred):
    out=[]
    for q in E[a]:
        s,_,ev=q[6].partition(' : ')
        if pred(q): out.append((short(s),q[5][2:].upper(),ev))
    return out
def edit(a):
    if a not in E:   # a row without a C6 patch: lbfix.py holds its edit
        subprocess.run(['git','checkout','-q','--','rebuild/src/compiled/'+census_pairs.catalog(W)[a]['Source']],cwd=W,check=True); return
    f=E[a][0][2]; p=W+'/'+f
    subprocess.run(['git','checkout','-q','--',f],cwd=W,check=True); head=open(p,'rb').read()
    r=subprocess.run(['patch','-p1','-s','--binary','-i','%s/diffs/%s.diff'%(P,a)],cwd=W,capture_output=True,text=True)
    if r.returncode: sys.exit(a+' '+r.stdout)
    t=open(p,'rb').read(); crlf=b'\r\n' in head; 
    import difflib
    H=[x.rstrip(b'\r') for x in head.split(b'\n')]; N=[x.rstrip(b'\r') for x in t.split(b'\n')]
    out=[]
    D=items(a,lambda q:q[0][:2]=='D:'); used=0
    for tag,i1,i2,j1,j2 in difflib.SequenceMatcher(None,H,N,False).get_opcodes():
        if tag=='equal': out+=N[j1:j2]; continue
        blk=[x.decode('latin1') for x in N[j1:j2]]; old=[x.decode('latin1') for x in H[i1:i2]]
        res=[]
        for x in blk:
            m=re.fullmatch(r'#define (\w+)',x)
            if m:
                it=items(a,lambda q:m.group(1) in q[4]) or items(a,lambda q:q[0][:2]=='M:')
                g=[z for z in it if 'equals the home' not in z[2]]; g=[z for z in g if 'used by: none' not in z[2]] or g; e=[z for z in it if 'equals the home' in z[2]]
                c=[]
                if g: c.append('only declared here: '+', '.join('%s 0x%s'%z[:2] for z in g))
                if e: c.append('same body as the landed '+', '.join('%s 0x%s'%z[:2] for z in e))
                res.append(x+'   // '+'; '.join(c)); continue
            b=[q for q in E[a] if q[0][:2]=='B:']
            if b and re.search(r'\( | \(|&  ',x):   # the patch's token spacing
                x0=x; ind=re.match(r'\s*',x).group(); x=x[len(ind):]
                x=re.sub(r'\s+',' ',x); x=re.sub(r'\( ','(',x); x=re.sub(r' ([),;])',r'\1',x); x=re.sub(r'(?<!\bfor)(?<!\bif)(?<!\bwhile)(?<=\w) \(','(',x); x=re.sub(r'\+\+ ','++',x); x=re.sub(r'& \*','&*',x); x=re.sub(r' &(?=[),])','&',x)
                x=re.sub(r'\* (?=\w+[),;])','*',x); x=x.replace('( )','()'); x=ind+x+'   // as the landed row 0x'+b[0][5][2:].upper()
            if x.startswith('class ') and 'template<>' in x: continue   # STL_SPECDECL: not taken
            res.append(x)
        if not any(re.search(r'\S',x) for x in res) and D:   # a definition left: say where it is
            res=['// '+', '.join('%s: landed row 0x%s'%z[:2] for z in D)+'; not defined here.']
        elif D and tag=='replace' and len(D)==1 and res and res[-1].rstrip().endswith(';') and len(res)<4 and not any('#define' in x for x in res) and len(res[-1])<170:
            res[-1]=res[-1].rstrip()+'   // landed row 0x%s'%D[0][1]
        out+=[x.encode('latin1') for x in res]
    b=(b'\r\n' if crlf else b'\n').join(out); open(p,'wb').write(b)
if __name__=='__main__':
    ent=census_pairs.catalog(W)
    for a in sys.argv[1:]:
        edit(a); lbfix.fix(a,W+'/rebuild/src/compiled/'+ent[a]['Source']); o=flagline.fix(W+'/rebuild/src/compiled/'+ent[a]['Source'],ent[a].get('CompilerFlags',''))
        if o is not None: print('flags line',a,o,'->',ent[a].get('CompilerFlags','') or '(none)')
