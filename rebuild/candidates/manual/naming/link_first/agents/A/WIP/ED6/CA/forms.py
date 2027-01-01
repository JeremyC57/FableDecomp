"""forms.py SUBSTR.. : who holds each form of the symbols that contain all substrings (object folder OBJ, default lanes/LK2/lp5): size, hash without relocations, used, count, first holders"""
import os,sys,glob,hashlib,subprocess
S=os.environ['S']; A=sys.argv[:]; src=open(S+'/keep/ED6/cmp3.py').read(); sys.argv=['x']; exec(src[:src.index('\nimport re')])
D=os.environ.get('OBJ',S+'/lanes/LK2/lp5/obj'); out={}
fs=subprocess.run("cd %s && ls | grep obj$ | xargs grep -l -F -- '%s'"%(D,A[1]),shell=True,capture_output=True,text=True).stdout.split()
for f in sorted(fs):
    F=funcs(D+'/'+f)
    for k,(sel,b,R) in F.items():
        if all(x in k for x in A[1:]):
            x=bytearray(b)
            for o,_ in R: x[o:o+4]=b'\0\0\0\0'
            h=hashlib.sha1(bytes(x)+repr([n for _,n in R if not n.startswith('$')]).encode()).hexdigest()[:8]; u=any(any(y==k for _,y in t[2]) for t in F.values()); out.setdefault((k,len(b),h),[]).append(os.path.basename(f)[:8]+('' if u else '-'))
for (k,n,h),w in sorted(out.items()): print(n,h,len(w),' '.join(w[:12]),'|',k[:120])
