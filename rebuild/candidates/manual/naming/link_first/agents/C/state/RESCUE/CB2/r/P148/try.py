# try.py [ROW..] : every used copy of LEAFHOME_COPIES.tsv (NODUP, same name, no GetSubDef/GetDef): its definition out of the row's text (declared only), and the row's own function against HEAD's object
import re,sys,os,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad/'; P=S+'lanes/CB2/r/P148/'; W=S+'wt_coord/'
exec(open(S+'lanes/CB2/tools/plan148.py').read().split("for k,n,pl,r,h,sz,sy in sorted")[0])
src=open(S+'lanes/CB2/r/C_ALIVESLOT_1/reduce.py').read(); ns={}; exec('import sys,re,subprocess,struct,os\n'+src[src.index('def obj'):src.index('def cc')],ns); obj=ns['obj']
def cc(p,o,fl):
    if os.path.exists(o): os.remove(o)
    r=subprocess.run(['bash','-c','. %slanes/CB2/e.sh; cd %swt_cb2_h; timeout 200 nice -n 10 python3 -I tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py %s %s %s -I$PWD/rebuild/include -I$PWD/rebuild/src/compiled/%s </dev/null 2>&1'%(S,S,p,o,fl,os.path.dirname(cur))],capture_output=True,text=True)
    return obj(o) if os.path.exists(o) else r.stdout[-400:]
def name(sy):
    m=re.match(r'\?\?1(\w+)',sy)
    if m: return '~'+m[1]
    if sy.startswith('??Y'): return 'operator+='
    if sy.startswith('??A'): return 'operator[]'
    return re.match(r'\?+\$?(\w+)',sy)[1]
def cut(t,sy):
    nm=name(sy); out=[]; q=None
    tn={'??$Transfer@M':'<float>','??$Transfer@J':'<long>','??$Transfer@VC3':'<C3DVector>','??$Transfer@VCC':'<CCharString>'}; nm2=nm+next((v for k,v in tn.items() if sy.startswith(k)),'')
    for m in re.finditer(re.escape(nm2)+r'\s*(?:<[^;(){}]*>)?\s*\(',t):
        i=m.end(); d=1
        while d and i<len(t): d+=(t[i]=='(')-(t[i]==')'); i+=1
        mm=re.match(r'(\s|const\b|/\*.*?\*/|//[^\n]*\n|:[^{;]*)*\{',t[i:])
        if not mm: continue
        b=max(t.rfind(';',0,m.start()),t.rfind('}',0,m.start()),t.rfind('\n#',0,m.start()),t.rfind('{',0,m.start()))+1
        if t[b-1]!='\n' and t[b:b+1]=='#' or t[b-1:b+1]=='\n#': b=t.index('\n',b+1)+1
        while re.match(r'\s*(//[^\n]*\n|#[^\n]*\n)',t[b:]): b+=re.match(r'\s*(//[^\n]*\n|#[^\n]*\n)',t[b:]).end()
        sig=t[b:i]+(' const' if re.match(r'\s*const\b',t[i:]) else ''); j=i+mm.end(); d=1
        while d and j<len(t): d+=(t[j]=='{')-(t[j]=='}'); j+=1
        if b>=m.start(): b=t.rfind('\n',0,m.start())+1; sig=t[b:i]+(' const' if re.match(r'\s*const\b',t[i:]) else '')
        if re.search(r'\b(if|for|while|return|class|struct)\b',sig.split('(')[0]): continue
        q=(b,j,sig); break
    if not q: return None
    b,j,sig=q; csig=re.sub(r'//[^\n]*|/\*.*?\*/','',sig,flags=re.S); csig='\n'.join(x for x in csig.split('\n') if x.strip() and not x.startswith('#')); csig=re.sub(r'__declspec\(noinline\)\s*|FABLE_QUADRIC_BOUNDARY\s*','',csig); sp=csig.split('(')[0]
    if re.search(r'::\s*'+re.escape(nm),sp) and 'template' not in sp and not re.search(r'\bN[A-Z]\w+::'+re.escape(nm),sp): new=''   # member: the class declares it
    elif 'NProgressDisplay::' in sp or 'NShape::' in sp: new=''
    else: new=re.sub(r'__declspec\(noinline\)\s*','',csig).strip()+';'
    return t[:b]+'\n'+new+t[j:]
from collections import OrderedDict
G=OrderedDict()
for k,n,pl,r,h,sz,sy in sorted(rows,key=lambda r:r[3]): G.setdefault(r,[]).append((h,sy))
done=set(l.split()[0] for l in open(P+'done.txt')) if os.path.exists(P+'done.txt') else set()
for r in sys.argv[1:] or [g for g in G if g not in done]:
    cur=cat[r][0]; fl=cat[r][1].replace('-','',1) if cat[r][1]=='-' else cat[r][1]; t,_=text(r); u=t; miss=[]
    leaf=None; m=re.search(r'// Leaf: (\S+)',t); leaf=m and m[1]
    for h,sy in G[r]:
        v=cut(u,sy)
        if v is None: miss.append(name(sy)+'@'+h)
        else: u=v
    if miss: print(r,'NOTEXT in the row',miss,flush=True)
    if u==t: continue
    open(P+r+'.h.cpp','w',encoding='latin-1').write(t); open(P+r+'.n.cpp','w',encoding='latin-1').write(u)
    A=cc(P+r+'.h.cpp',P+r+'.h.obj',fl); B=cc(P+r+'.n.cpp',P+r+'.n.obj',fl)
    if isinstance(A,str): print(r,'HEAD text does not compile here',A[-150:].replace('\n',' '),flush=True); continue
    if isinstance(B,str): print(r,'COMPILE',B[:330].replace('\n',' '),flush=True); continue
    own=[ ]
    for x in A:
        for nme,_ in x[3]:
            s=nme.decode()
            if r in cat and (s==leaf): own.append(x)
    if not own:   # the self symbol from the table
        for l in open(W+'rebuild/oracles/self_symbols.tsv'):
            if l.startswith(r+'\t'): leaf=l.split('\t')[1]; break
        own=[x for x in A if any(nm.decode()==leaf for nm,_ in x[3])]
    C=[x for x in B if any(nm.decode()==leaf for nm,_ in x[3])]; sz=lambda q:len(q[0][1]) if q else 0
    print(r,'EQUAL' if own and own[0] in B else 'DIFF %d -> %d bytes'%(sz(own),sz(C))+(' only names' if C and own and C[0][1]==own[0][1] else ' code same but %d bytes'%sum(a!=b for a,b in zip(own[0][1],C[0][1])) if C and own and sz(C)==sz(own) else '') if own else 'NO LEAF','declared only:',' '.join(name(sy)+'@'+h for h,sy in G[r] if name(sy)+'@'+h not in miss),leaf,'(flags',(fl or '-')+')',flush=True)
