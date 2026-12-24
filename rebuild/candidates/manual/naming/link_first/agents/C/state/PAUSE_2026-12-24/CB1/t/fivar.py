# fivar.py ROW: replace each FABLE_FORCEINLINE of the row by `inline`, each __declspec(noinline) and each auto_inline pair by nothing; one by one and all; prints own function and copies
import sys,re,glob,subprocess,os
L=os.environ['L']; a=sys.argv[1]; F=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; t=open(F,newline='').read(); out=[]
def g(n,x):
    open(F,'w',newline='').write(x); e=subprocess.run(['python3',L+'/t/eqall2.py',a],capture_output=True,text=True).stdout.strip().split('\n')[-1]
    q=subprocess.run(['python3',L+'/t/neqx.py',L+'/v12/cx',a],capture_output=True,text=True).stdout
    print(n,'|',e[:60],'|',re.findall(r"\['([0-9a-f]{8})'\] (\d+) bytes",q),re.findall(r'equal \d+',q),flush=True)
try:
    g('as is',t)
    def nm(i): return re.search(r'(\w+)\(',t[i+18:]).group(1)
    f=[m.start() for m in re.finditer('FABLE_FORCEINLINE',t)]
    for i in f: g('inline '+nm(i),t[:i]+'inline'+t[i+17:])
    g('all inline',t.replace('FABLE_FORCEINLINE','inline'))
    n=[m.start() for m in re.finditer(r'__declspec\(noinline\) ',t)]
    for i in n: g('no noinline '+nm(i+4),t[:i]+t[i+21:])
    g('no noinline at all',t.replace('__declspec(noinline) ',''))
    g('no auto_inline pragmas',re.sub(r'#pragma auto_inline\(\w+\)\r?\n','',t))
finally: open(F,'w',newline='').write(t)
