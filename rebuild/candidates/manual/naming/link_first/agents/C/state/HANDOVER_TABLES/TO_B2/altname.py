"""altname.py FOLDER [ROW...]: tests (draft, else landed) whose /alternatename names a function that a C library of the test link defines too: the library's own definition wins, so the stand-in never runs"""
import os,re,sys,glob,subprocess
L=os.environ['L'];S=os.environ['S'];F=L+'/v12/'+sys.argv[1]; c=S+'/cb1tmp/crtsyms.txt'
if not os.path.exists(c):
    s=set()
    for l in glob.glob(S+'/wine/vc71rtm/**/*.[lL][iI][bB]',recursive=True):
        if os.path.basename(l).lower() in ('libcmt.lib','libc.lib','msvcrt.lib','oldnames.lib','kernel32.lib','libcpmt.lib','libcp.lib'):
            r=subprocess.run(['llvm-nm','--defined-only','--just-symbol-name',l],capture_output=True,text=True,errors='replace').stdout; s|={x.strip() for x in r.split('\n') if x.strip() and not x.rstrip().endswith(':')}; print('lib',l,len(s),file=sys.stderr)
    open(c,'w').write('\n'.join(sorted(s)))
C=set(open(c).read().split('\n')); rows=sys.argv[2:] or open(F+'/all.lst').read().split(); n=m=0
for a in rows:
    t=(glob.glob(F+'/test/*%s*.cpp'%a)+glob.glob(S+'/wt_coord/rebuild/tests/*/*/*_%s_test.cpp'%a))[:1]
    if not t: print('NO TEST',a); continue
    m+=1; x=open(t[0],encoding='latin-1').read()
    for k in re.findall(r'alternatename:([^=\s"]+)=',x):
        if k in C: n+=1; print(a,k,'draft' if F in t[0] else 'landed',os.path.basename(t[0]))
    if re.search(r'alternatename:"?\s*(?:#|"\s*\w)',x): print('MACRO',a,os.path.basename(t[0]))
print('#',sys.argv[1],m,'tests,',n,'stand-ins that the library shadows')
sys.exit(1 if n else 0)
