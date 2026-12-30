import os,subprocess,re
L=os.environ['L'];D=os.environ['KITS']+'/C_MOVIEDTOR_1'; old=open(D+'/README.md').read(); t=open(L+'/readme_mov.md').read()
eff='''- `??1CScriptGameResourceObjectMovieBase@@UAE@XZ` changed in 22 rows, `??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z` in 21 (0x00EB7B00 has none), both as in the table above.
- `??1?$CCountedPointer@VCScriptGameResourceObjectMovieBase@@@@QAE@XZ` came in 22 rows; `?ReleaseData@?$CCountedPointer@VCScriptGameResourceObjectMovieBase@@@@QAEXXZ` in one (REL).
- Nothing else changed: the rows' own functions, class tables and constants are the same bytes with the same names. Changed lines, all of them: 22 lines with the declaration and 5 forward declarations removed.'''
def r(a,b):
    global t; assert t.count(a)>=1,a; t=t.replace(a,b)
rel=[]
import sys; sys.path[:0]=[os.environ['LT']+'/naming_batch',os.environ['LT']+'/coordinator']
import decl_check as DC
for a in open(D+'/rows.txt').read().split():
    h,n=[{str(k[2]) for k in DC._key(DC.read(f'{L}/b/C_MOVIEDTOR_1/_work/obj/{a}.{x}.obj')[0])} for x in('head','new')]
    if any(x.startswith('?ReleaseData@?$CCountedPointer@VCScriptGameResourceObjectMovieBase') for x in n-h): rel.append('0x'+a.upper())
r('EFFECT',eff.replace('REL',' '.join(rel)+'; nothing refers to it, and it has no function of its own in Fable.exe'))
r('BASESHA',re.search(r'Built at (\w+)',old)[1])
r('PKLINE','22 rows, 0 findings'); r('TESTLINE','22 rows, 0 not PASS')
r('STEP6','20 OK, 2 BETTER. BETTER means that a slot was wrong before and still is: slot 0 of `CScriptThing` in 0x00DB2B10 (`??_GCScriptThing`, open work, C_STHINGDTOR_1) and slot 0 of `CScriptGameResourceObjectScriptedThingBase` in 0x00EA0090')
m=re.search(r'\n## Copies that differ.*?(?=\n## Landing)',old,re.S)
if m: t=t.replace('\n## Landing',m[0].rstrip()+'\n\n## Landing')
open(D+'/README.md','w').write(t); print(rel, re.findall(r'\b[A-Z]{5,}SHA|STEPS|PREBASE',t))
