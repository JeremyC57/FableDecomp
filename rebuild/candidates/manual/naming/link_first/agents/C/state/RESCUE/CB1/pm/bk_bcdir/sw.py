"""adds the new switches to the sources and tests of bc that need them; CScriptHost token test with cpp over the kit's headers"""
import os,re,subprocess,glob
L=os.environ['L']; D=L+'/v12/bc/'; W=os.environ['W']; S=os.environ['S']; T=L+'/pm/hpk_C_BANK_CLASS_1/t/rebuild/include'
r=lambda p: open(p,encoding='latin-1',newline='').read()
def add(p,name):
    t=r(p)
    if re.search(r'(?m)^#define %s\s*$'%name,t): return 0
    m=re.search(r'(?m)^#(define FABLE_(?!TEST)|include "(libpk|engine|\.\.|rebuild|stlport))',t); 
    if not m: print('NO PLACE',p); return 0
    open(p,'w',encoding='latin-1',newline='').write(t[:m.start()]+'#define %s\n'%name+t[m.start():]); return 1
n={}
def A(p,s): n[s]=n.get(s,0)+add(p,s)
for p in sorted(glob.glob(D+'src/*.cpp')+glob.glob(D+'test/*.cpp')):
    t=r(p); a=os.path.basename(p)[:8]
    if '/src/' in p and a in('00c08d40','00c100f0','00c10100'): A(p,'FABLE_RETAIL_CITEMDISPATCHER_LOCK')
    if re.search(r'CDriverVisitor|CFindDriverByIndex',re.sub(r'//.*','',t)): A(p,'FABLE_RETAIL_CDRIVERVISITOR_CLASSES')
    if a=='00c17640' or 'operator<<(const void' in t: A(p,'FABLE_RETAIL_CSTRING_APPEND_POINTER')
    if re.search(r'(?m)^#define FABLE_RETAIL_BANK_CLASS(_NAME)?\s*$',t): continue
    q=subprocess.run(['cpp','-P','-nostdinc','-undef','-D_MSC_VER=1310','-D_M_IX86=600','-D_WIN32','-x','c++','-I',D+'inc','-I',T,'-I',S+'/stubinc_equiv','-idirafter',W+'/rebuild/include',p],capture_output=True,text=True,errors='replace').stdout
    if re.search(r'\bCScriptHost\b',q): A(p,'FABLE_RETAIL_BANK_CLASS_NAME')
print(n)
