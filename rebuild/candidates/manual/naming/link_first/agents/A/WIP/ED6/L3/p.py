"""p.py : 005a04f7 (and its thin row 0059b79a): both LowerBound 0x0040F020 0x004365B0 as in Fable.exe -> w/p1"""
import os,re
exec(open(os.environ['S']+'/keep/ED6/L3/f.py').read().split("rows=[]")[0].replace("D='w/f1/'","D='w/p1/'"))
p,t=rd('005a04f7'); k='#define FABLE_RETAIL_STLP_MAP\n'; assert k in t
t=t.replace(k,k+"""#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER   // 0x0040F020 and 0x004365B0 are speed code, this function is size code
#define FABLE_RETAIL_CVECTORMAP_CONST_LOWERBOUND_SPEED_OWNER_PASS27
""",1)
wr(p,t); open(D+'rows','w').write('005a04f7\n')
