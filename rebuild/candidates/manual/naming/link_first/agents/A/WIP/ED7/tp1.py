"""tp1.py : trial texts of C_TWOPI_1 in lanes/ED7/w/tp (stage form)"""
import sys; sys.path.insert(0,__file__.rsplit('/',1)[0]); from lib7 import *; import shutil
st=L7+'w/tp'; shutil.rmtree(st+'/rebuild',ignore_errors=True); os.makedirs(st,exist_ok=True)
R='00697f80 006e94d0 007348c0 0074a5d0 0074e140 00787ae0 00803540 0080d300 00853830 00853ba0 00872af0 008764e0 0087bd70 0087d590 0089bdf0 008fc050 0097a1b0 00a0c450 00a55f90 00b16410 00b81820 008185b0 0087aa10 0087aff0 0096e830 00816410'.split()
D='(double)6.2831855f'
def put(a,f):
    s='rebuild/src/compiled/'+C()[a]['Source']; t=open(W+s,encoding='latin1',newline='').read(); n=f(t); assert n!=t,a; p=st+'/'+s; os.makedirs(os.path.dirname(p),exist_ok=True); open(p,'w',encoding='latin1',newline='').write(n)
def gen(t):
    t=re.sub(r'^#define FABLE_RETAIL_MATH_TRIG_TWO_PI[^\n]*\n','',t,flags=re.M); t=re.sub(r'^extern const double TWO_PI;[^\n]*\n','',t,flags=re.M); o=[]
    for l in t.split('\n'):
        if not l.startswith('//'): c,x,m=l.partition('//'); l=re.sub(r'\bTWO_PI\b',D,c)+x+m
        o.append(l)
    return '\n'.join(o)
for a in R:
    if a in('008185b0','0087aa10','0087aff0','0096e830','00816410'): continue
    put(a,gen)
SP=' (double)6.2831855f'
def f1(t):
    i=t.index('#define FABLE_RETAIL_CREATURE_NAV_FLEE_COVER_PASS30'); j=t.index('extern const float DELTA_NOTIONAL_ZERO;'); t=t[:i]+'#include "engine/GFSin.h"\n#include "engine/GFCos.h"\n'+t[j:]; return re.sub(r'^inline double __fastcall GF(Sin|Cos)\(float angle\)[^\n]*\n','',t,flags=re.M)
put('008185b0',f1)
f2=lambda t: re.sub(r'^#(define FABLE_RETAIL_CREATURE_NAV_FLEE_COVER_PASS30|define FABLE_RETAIL_MATH_TRIG_TWO_PI|include "engine/GFTwoPi_Flee.h")[^\n]*\n','',t,flags=re.M)
put('0087aa10',f2); put('0087aff0',f2)
def f3(t):
    t=re.sub(r'^const double TWO_PI[^\n]*\n','',t,flags=re.M); return re.sub(r'^inline double FABLE_FASTCALL GFCos[^\n]*\n','#include "engine/GFCos.h"\n',t,flags=re.M)
put('0096e830',f3)
open(st+'/rows','w').write('\n'.join(R)+'\n')
