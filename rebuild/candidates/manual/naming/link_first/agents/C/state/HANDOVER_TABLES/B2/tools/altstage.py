"""altstage.py DIR...: like C's altname.py, for the tests under any folder; prints stand-ins that a C library shadows"""
import os,re,sys,glob,subprocess
S=os.environ['S']; c=os.path.dirname(os.path.abspath(__file__))+'/crtsyms.txt'
if not os.path.exists(c):
    s=set()
    for l in glob.glob(S+'/wine/vc71rtm/**/*.[lL][iI][bB]',recursive=True):
        if os.path.basename(l).lower() in ('libcmt.lib','libc.lib','msvcrt.lib','oldnames.lib','kernel32.lib','libcpmt.lib','libcp.lib'):
            r=subprocess.run(['llvm-nm','--defined-only','--just-symbol-name',l],capture_output=True,text=True,errors='replace').stdout
            s|={x.strip() for x in r.split('\n') if x.strip() and not x.rstrip().endswith(':')}
    open(c,'w').write('\n'.join(sorted(s)))
C=set(open(c).read().split('\n')); print('library names',len(C),'control _malloc','_malloc' in C); bad=0
for d in sys.argv[1:]:
    m=n=k0=0
    for p,_,fs in os.walk(d):
        for f in fs:
            if not f.endswith('.cpp') or 'test' not in p+f: continue
            m+=1; x=open(p+'/'+f,encoding='latin-1').read()
            for k in re.findall(r'alternatename:([^=\s"]+)=',x):
                k0+=1
                if k in C: n+=1; print(' ',f,k)
            if re.search(r'alternatename:"?\s*(?:#|"\s*\w)',x): print('  MACRO',f)
    print(os.path.relpath(d,S),m,'tests',k0,'stand-ins',n,'shadowed'); bad+=n
sys.exit(1 if bad else 0)
