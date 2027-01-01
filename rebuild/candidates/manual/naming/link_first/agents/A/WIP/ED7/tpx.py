"""tpx.py : adds to the stage $L/w/L4 the 15 rows (and CombatActionTurningPredicate.inl) whose local constant TWO_PI goes: the plain value stands in the expression"""
import sys; sys.path.insert(0,__file__.rsplit('/',1)[0]); from lib7 import *
st=L7+'w/L4/'; R='006977f0 006a7150 007d7f10 00875120 00878a80 00878be0 008ea3f0 008ebb50 008ebc90 008f06f0 00a14040 00a14260 00baa870 00cbe693 00e64210'.split(); V='(double)6.2831855f'
def f(t):
    t,n=re.subn(r'^(static )?const (float|double) TWO_PI = [^\n]*\n','',t,flags=re.M); assert n==1,n
    t=t.replace('(double)TWO_PI',V); t=re.sub(r'(?<![\w])TWO_PI\b',V,t); return t
for p in ['rebuild/src/compiled/'+C()[a]['Source'] for a in R]+['rebuild/include/engine/CombatActionTurningPredicate.inl']:
    t=open(W+p,encoding='latin1',newline='').read(); u=f(t); q=st+p; os.makedirs(os.path.dirname(q),exist_ok=True); open(q,'w',encoding='latin1',newline='').write(u)
open(st+'rowsx','w').write(' '.join(R))
