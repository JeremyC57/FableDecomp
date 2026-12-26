"""linecount.py KIT...: headers of the kit's patch whose edit moves lines (net != 0), the first line of an assert / __LINE__ in the header after the first moved line, and the number of landed files that include the header directly"""
import os,re,sys,subprocess
L=os.environ['L']; O=os.environ.get('BASEREF','origin/FullDecomp-C'); W=os.environ['W']
def g(*a): return subprocess.run(['git','-C',W]+list(a),capture_output=True,text=True,errors='replace').stdout
for k in sys.argv[1:]:
    for d in re.split(r'(?m)^diff --git ',open(L+'/k/%s.patch'%k,errors='replace').read())[1:]:
        m=re.search(r'^--- (?:a/)?(rebuild/include/\S+)',d,re.M)
        if not m: continue
        f=m[1]; cur=0; first=None
        for h in re.split(r'(?m)^(?=@@ )',d)[1:]:
            q=re.match(r'@@ -(\d+)(?:,(\d+))? \+(\d+)(?:,(\d+))?',h); n=int(q[1]); 
            for l in h.split('\n')[1:]:
                if l[:1]=='+': cur+=1
                elif l[:1]=='-': cur-=1; n+=1
                elif l[:1]==' ':
                    if cur and first is None: first=n
                    n+=1
                    if not cur: first=None
        if first is None: continue
        t=g('show',O+':'+f).split('\n'); a=[i+1 for i,l in enumerate(t) if re.search(r'STATIC_ASSERT|__LINE__',l) and i+1>=first and not l.startswith('#define')]
        n=len(g('grep','-l','-F','"%s"'%f[len('rebuild/include/'):],O,'--','rebuild/src','rebuild/tests','rebuild/include').splitlines())
        print(k,f[16:],'moves lines from %d net %+d'%(first,cur),'assert at',a[0] if a else '-','includers',n)
