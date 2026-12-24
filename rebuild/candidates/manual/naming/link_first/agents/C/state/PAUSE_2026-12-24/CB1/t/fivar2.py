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
    A=t.replace('FABLE_FORCEINLINE','inline'); N=lambda x:x.replace('__declspec(noinline) ',''); P=lambda x:re.sub(r'#pragma auto_inline\(\w+\)\r?\n','',x)
    g('inline, pragmas only',N(A)); g('inline, noinline only',P(A)); g('inline, nothing',P(N(A)))
    g('force, nothing',P(N(t)))
finally: open(F,'w',newline='').write(t)
