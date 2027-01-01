"""var.py [FIRST]: wrong variants of the unit. Each has one mistake; the unit is compiled and the row's own test is run on the object. A test must say FAIL."""
import os,sys,re,subprocess
W=os.environ['W']; K=os.environ['L']+'/kit_C_FRONTEND_1'; U='rebuild/src/compiled/00/49/CFrontendGameComponent_Input_004963a0.cpp'; C=open(K+'/st/'+U,encoding='latin1').read(); V=[]
TST={a:[f for f in os.listdir(K+'/st/rebuild/tests/00/49') if a in f][0] for a in '004963a0 00495fe0 004944c0 00494520 00494680 00494770'.split()}
def body(a,sig):
    i=re.search(r'(?m)^(?!//)[^\n]*CFrontendGameComponent'+re.escape(sig),C).start(); i=C.index('\n{',i); return i,C.index('\n}\n',i) if '\n}\n' in C[i:] else len(C)
def v(a,sig,x,y):
    i,e=body(a,sig); k=C.index(x,i,e); V.append((a,C[:k]+y+C[k+len(x):],x+' -> '+(y or '(nothing)')))
v('004944c0','::ClearString()','sizeof(String)','sizeof(String) - 1'); v('004944c0','::ClearString()','StringPos = 0;','')
for a,n in('00494520','Profile'),('00494680','World'),('00494770','Save'):
    s='::GetMaxVisible%sNumber()'%n; v(a,s,'<= 8','<= 9'); v(a,s,'<= 8','< 8'); V.pop(); v(a,s,'return 8;','return 7;'); v(a,s,'%sNames.size()'%n,'(long)%sNames.size()'%n); o={'Profile':'Save','World':'Save','Save':'World'}[n]; v(a,s,'%sNamesOffset'%n,'%sNamesOffset'%o)
s='::SetMode('; [v('00495fe0',s,*x) for x in(('Mode = mode;',''),('CursorHighlight = 1;','CursorHighlight = 0;'),('ClearString();',''),('Mode == 10','Mode == 9'),('mode == 11','mode == 12'),('mode == 12','mode == 13'),('GetSaveNames(SaveNames)','GetProfileNames(ProfileNames)'),('GetProfileNames(ProfileNames)','GetProfileNames(SaveNames)'),('SaveNamesOffset = 0;',''),('ProfileNamesOffset = 0;',''),('WorldToLoad','SaveToLoad'),('L""','L"1"'))]
# Input: every comparison, number, flag and call in turn
i,e=body('004963a0','::Input()')
for p,f in((r'==',lambda m:'!='),(r'(?<=CursorHighlight )<(?= )|(?<=highlight )<(?= )|(?<=number )<=(?= )|(?<=highlight )<=(?= )',lambda m:{'<':'<=','<=':'<'}[m]),(r'(?<=highlight )>=?(?= )|(?<=number )>=(?= )|(?<=Y )>(?= )',lambda m:{'>':'>=','>=':'>'}[m]),(r'(?<=Y )<(?= )',lambda m:'<='),(r'-?0\.5f',lambda m:'0.25f' if m[0]!='-' else '-0.25f'),(r'(?<=\))0x[0-9a-f]+\b|(?<=\))\d+\b',lambda m:str(int(m,0)+20)),(r'(?<== )\d+(?=;)|(?<=case )\d+(?=:)|(?<=CursorHighlight, )1, 7',lambda m:'1, 8' if ',' in m else str(int(m)+60)),(r'\btrue(?=;)',lambda m:'false'),(r'\bfalse(?=;)',lambda m:'true'),(r'\+\+Cur',lambda m:'--Cur'),(r'--Cur',lambda m:'++Cur'),(r'(?m)^ +(SetQuit|ShowMore\w+|Choose\w+|SetMode|GFWrapLimit<long, int, int>|CreateGame\w* =|CreateEditor =|CreateReleaseFrontEnd =)[^;]*;',lambda m:''),(r'(?m)^ +handled = true;',lambda m:''),(r'\bWorld|\bSave|(?<=GetMaxVisible)World|(?<=GetMaxVisible)Save|(?<=GetMaxVisible)Profile|(?<=Choose)World|(?<=Choose)Save|(?<=Choose)Profile|(?<=ShowMore)World|(?<=ShowMore)Save|(?<=ShowMore)Profile',lambda m:{'World':'Save','Save':'Profile','Profile':'World'}[m]),(r'GPInputManager->(Update|EventScanEnd)\([^)]*\);',lambda m:''),(r'case 7:\n(?= +CreateRel)',lambda m:'')):
    for m in re.finditer(p,C[i:e]):
        a,b=i+m.start(),i+m.end(); ln=C.count('\n',0,a)+1; n=f(m[0]); V.append(('004963a0',C[:a]+n+C[b:],'line %d: %s: %s -> %s'%(ln,C.split('\n')[ln-1].strip()[:90],m[0].strip(),n or '(nothing)')))
ONLY=os.environ.get('ONLY','')   # ONLY=text : the variants whose description holds the text
if 'list' in sys.argv: [print(a,d) for a,_,d in V]; sys.exit()
env=dict(os.environ,FABLE_ROOT=W,FABLE_REPO=W,PYTHONPATH=os.environ['KEEP'],FABLE_HDR_OVERLAY=K+'/st/rebuild/include'); first=int(sys.argv[1]) if len(sys.argv)>1 else 0; D=K+'/uv'; os.makedirs(D,exist_ok=True); out=open(K+('/variants_only.tsv' if ONLY else '/variants.tsv'),'a' if first else 'w'); n=dict()
for k,(a,t,d) in enumerate(V):
    if k<first: continue
    if ONLY and ONLY not in d: continue
    open(D+'/u.cpp','w',encoding='latin1').write(t); o=D+'/u.obj'; os.path.exists(o) and os.remove(o)
    subprocess.run(['nice','-n','10','python3','-I','-B',W+'/tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',D+'/u.cpp',o],cwd=W,env=env,capture_output=True)
    if not os.path.exists(o): r='NO_OBJECT'
    else:
        T=K+'/st/rebuild/tests/00/49/'+TST[a]; p=re.search(r'#define PASS "([^"]*)"',open(T).read())[1]
        r=subprocess.run(['nice','-n','10','python3',os.environ['KEEP']+'/runtest.py',o,T,p,D+'/w'],env=env,capture_output=True,text=True).stdout.split()[0]
    n[r]=n.get(r,0)+1; out.write('%d\t%s\t%s\t%s\n'%(k,a,r,d)); out.flush()
print(len(V),n)
