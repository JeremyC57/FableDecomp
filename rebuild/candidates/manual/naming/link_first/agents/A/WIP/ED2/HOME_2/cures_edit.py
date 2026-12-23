"""cures_edit.py ROW=VARIANT ... : writes trycure.change() into the row in the worktree, with one comment line at the pragma behind the headers or at the end of the file"""
import os,sys,re
sys.path.insert(0,os.environ['KEEP']); V=[x.split('=') for x in sys.argv[1:]]; sys.argv[1:]=[]
import trycure as T
C1='// Behind the headers: inline functions of the headers then keep the speed setting that their landed homes have.\n'
C2='// VC7.1 compiles template functions with the setting that stands at the end of the file: size, as their landed homes.\n'
for a,v in V:
    p='rebuild/src/compiled/'+T.ent[a]['Source']; s=open(p,errors='surrogateescape',newline='').read(); assert '\r' not in s,a; t=T.change(s,v); h,e=v
    if h=='d': i=[m.end() for m in re.finditer(r'^[ \t]*#[ \t]*include.*\n(?:#endif.*\n)*',t,re.M)][-1]; t=t[:i]+C1+t[i:]
    if e!='k': assert e=='s'; assert t.endswith(T.ST[e]); t=t[:-len(T.ST[e])]+C2+T.ST[e]
    open(p,'w',errors='surrogateescape',newline='').write(t); print(a,v)
