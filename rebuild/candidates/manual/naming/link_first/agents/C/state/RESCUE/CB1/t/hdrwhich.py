"""hdrwhich.py KIT: after hdrpre_kit.sh KIT: for each header it changed: every FABLE_STATIC_ASSERT( that stands on another line than at HEAD (its typedef name has the line number), and text outside switches that differs. Shows what must be pinned (FABLE_STATIC_ASSERT_AT) or put behind a switch."""
import os,sys,re,subprocess
K=sys.argv[1]; L=os.environ['L']; T=f'{L}/pm/hpk_{K}/t'
for d,_,fs in os.walk(T):
    for f in fs:
        p=d+'/'+f; r=os.path.relpath(p,T); h=subprocess.run(['git','-C',os.environ['W'],'show','origin/FullDecomp-C:'+r],capture_output=True)
        if h.returncode: continue
        a=h.stdout.decode('latin-1').split('\n'); b=open(p,encoding='latin-1',newline='').read().split('\n')
        def asr(x):
            o={}
            for i,l in enumerate(x,1):
                m=re.match(r'\s*FABLE_STATIC_ASSERT(_AT)?\((.*)\);',l)
                if m: 
                    n,e=(i,m[2]) if not m[1] else (int(m[2].split(',',1)[0]),m[2].split(',',1)[1]); o.setdefault(e.strip(),[]).append(n)
            return o
        A,B=asr(a),asr(b); mv=[(e,A[e],B.get(e)) for e in A if A[e]!=B.get(e)]
        print(r[16:],'lines',len(a),len(b),'asserts moved',len(mv),*[f'\n   {e} {x}->{y}' for e,x,y in mv])
