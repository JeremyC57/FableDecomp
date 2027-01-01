"""emu_pairs.py PAIRS.tsv OBJDIR OUT : per (row, home, name) at the head: state against Fable.exe, reached from the row's own function, and RS4's emulator on Fable.exe's function v the copy"""
import sys,os; AR=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']+'/used')
from emu2 import *
und={}
for l in open(AR[0]):
    n=l.rstrip('\n').split('\t')[4]; und[n]=M.subprocess.run(['llvm-undname',n],capture_output=True,text=True).stdout.strip().split('\n')[-1]
K.D=os.path.abspath(AR[1])+'/'; out=[]
for l in open(AR[0]):
    row,home,cl,kind,n=l.rstrip('\n').split('\t'); o=Ob(K.D+row+'.obj'); f=ah(n); h=int(home,16)
    if f not in o.fn: out.append((row,home,kind,'gone','-','-','-','-','-','-','-',n)); continue
    d,Rl,sc,v=o.code(f); st,tx=scan.compare(o,f,home); L,seen=flen(h)
    own=[g for g in o.fn if row in T.get(g,()) and g!=f]; rs={}; [rs.update(o.reach(g)) for g in own]; used=('own missing' if not own else 'used' if sc in rs else 'not used')
    try:
        real=next(x for x in E.ob(row).ext if ah(x.decode('latin1'))==f) if f.encode() not in E.ob(row).ext else f.encode()
    except StopIteration: real=None
    try: vd,us,cv,df=M.compare(E,h,row,(real or f.encode()).decode('latin1'),rd(h,L),d,M.rkind(und[n]))
    except Exception as x: vd,us,cv,df='error',0,'',repr(x)[:160]
    out.append((row,home,kind,st,used,L,len(d),vd,us,cv,str(df).replace('\t',' ')[:260],n)); print(*out[-1][:10],out[-1][10][:90],flush=True)
open(AR[2],'w').write('row\thome\tkind\tstate\tused\tsize_exe\tsize_copy\temu\truns\tcoverage\tdifference\tname\n'+''.join('\t'.join(map(str,x))+'\n' for x in out))
