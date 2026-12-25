"""od.py ROW SW,SW FUNCREGEX : compile e/ROW.cpp with the given switches (CINTELLIGENTPOINTER_*), print bytes that differ side by side with Fable.exe"""
import sys,re,subprocess,os,difflib
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/'; R=L+'r/C_IPTR/'; W=L+'../../wt_cb2_h'
a,sw,rx=sys.argv[1:4]; SS=dict(l.split('\t')[:2] for l in open(W+'/rebuild/oracles/self_symbols.tsv',errors='replace') if l.count('\t')>1)
if rx=='-': rx='^'+re.escape(SS[a] if a in SS else re.search(r'(?m)^// Leaf: *(\S+)',open(R+'e/%s.cpp'%a,encoding='latin-1').read())[1])+'$'
t=open(R+'e/%s.cpp'%a,encoding='latin-1').read(); t=re.sub(r'(?m)^#define FABLE_RETAIL_CINTELLIGENTPOINTER_\w+.*\n','',t)
i=re.search(r'(?m)^(?!//)',t).start(); t=t[:i]+''.join('#define FABLE_RETAIL_CINTELLIGENTPOINTER_%s\n'%x for x in sw.split(',') if x)+t[i:]
d=R+'od'; os.makedirs(d,exist_ok=True); open(d+'/%s.cpp'%a,'w',encoding='latin-1').write(t)
fl=subprocess.run(['python3',L+'tools/flagsof.py',a],capture_output=True,text=True,cwd=W).stdout.split()
r=subprocess.run(['python3','-I','tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',d+'/%s.cpp'%a,d+'/%s.obj'%a]+fl+os.environ.get('XF','').split(),capture_output=True,text=True,cwd=W,env=dict(os.environ,FABLE_ROOT=os.path.realpath(W)))
e=[l for l in (r.stdout+r.stderr).split('\n') if 'error' in l]
if e: print('\n'.join(x[-200:] for x in e[:5])); sys.exit()
n=int(sys.argv[4]) if len(sys.argv)>4 else 400
f=lambda c: [re.sub(r'^\s*[0-9a-f]+:?\s+','',x) for x in subprocess.run(c,capture_output=True,text=True,cwd=W).stdout.split('\n') if re.match(r'\s+[0-9a-f]+:?\s',x)]
A=f(['python3',L+'tools/disas.py','%s:%d'%(a,n)]); B=f(['python3',L+'tools/objdis.py',d+'/%s.obj'%a,rx])
k=lambda s: re.sub(r'(?<=, )0$|(?<=\[)0(?=\])|0x[0-9a-f]{5,}(?: [^\]]*)?','@',re.sub(r'^(call|j\w+) .*(?<!\])$',r'\1 @',s.strip()))
def z(X): return [k(x) for x in X]
for l in difflib.unified_diff(z(A),z(B),'retail','ours',lineterm='',n=2): print(l[:110])
