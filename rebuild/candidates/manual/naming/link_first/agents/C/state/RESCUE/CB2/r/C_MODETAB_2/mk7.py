exec(open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_MODETAB_2/mk6.py').read())
# CRightHandedSet: GetRight only declared
for r in ('00740450','008d7370'):
    f=N+'e/'+r+'.cpp'; t=open(f,encoding='latin-1',newline='').read(); a='#define FABLE_RETAIL_CRIGHTHANDEDSET\n'; assert t.count(a)==1,r; open(f,'w',encoding='latin-1',newline='').write(t.replace(a,a+'#define FABLE_RETAIL_CRIGHTHANDEDSET_GETRIGHT_OUTOFLINE\n'))
# the table 0x012673CC of the base class
def srcof(r): return [l for l in os.popen('cd %s && git ls-files rebuild/src/compiled/00/%s'%(G2,r[2:4])).read().split() if l.endswith('_%s.cpp'%r)][0]
for r in ('00739ee0','007420e0','0084b840'): shutil.copy(G2+srcof(r),N+'head/'+r+'.cpp')
h,t,nl=head('00739ee0'); h=[l for l in h]
open(N+'e/00739ee0.cpp','w',encoding='latin-1',newline='').write('\n'.join(h)+'\n// Unit (account C, %s): the file of the constructor 0x0073EAC0, whose object emits the class table 0x012673CC (12 slots) and with it this function (no code of its own).\n//   The local classes had a table with one slot.\n#include "%s"\n'%(D,srcof('0073eac0').replace('rebuild/','../')))
DT=lambda c:'namespace {\n// Not part of the function: this use makes VC7.1 emit the implicit destructor (as in 0x0073EAC0).\nvoid ReferenceDestructor(NCreatureMode::%s* mode)\n{\n    mode->NCreatureMode::%s::~%s();\n}\n}\n'%(c,c,c)
SH='Class (account C, %s): the shared engine/NCreatureMode_%%s.h with the implicit destructor in place of the local copy with a written one and `__declspec(novtable)`: retail stores no table of the class itself, as an implicit destructor does.\n//   The base\'s table 0x012673CC has its 12 slots (it had one).'%D
B=defs('CMODEBASE_CTOR CMODEBASE_VIRTUALS')+LT_
c='CModeSleepBed'
keep('0084b840',c,B+NC+FL+'#define FABLE_RETAIL_CCOUNTEDPOINTER\n'+H(c)+DT(c),SH%c,('the class stays','`__declspec(novtable)` here','so the TU emits'))
c='CModeStrafe'
keep('007420e0',c,B+defs('CTHING CTCBASE CCLASS DEF_CLASS_BASE C3DVECTOR')+NC+FL+'#define FABLE_RETAIL_CCOUNTEDPOINTER\n#define FABLE_RETAIL_NCREATUREMODE_CMODESTRAFE_PASS24\n#include "fable_string.h"\n#include "engine/C3DVector.h"\n#include "engine/ETCInterfaceType.h"\n#include "engine/CThing.h"\n'+H(c)+DT(c),SH%c,('the class stays','`__declspec(novtable)` here','so the TU emits'))
# SleepBed: the destructor is the implicit one
f=IG+'NCreatureMode_CModeSleepBed.h'; t=open(f).read(); a=mem('virtual ~CModeSleepBed()','0x0084B840'); assert t.count(a)==1
open(f,'w').write(t.replace(a,'    // slot 0 through the implicit destructor 0x0084B840 (it stores no table of this class)\n'))
for r in ('0084b7c0','00848db0'):    # the implicit destructor of the class expands the base's
    f=N+'e/'+r+'.cpp'; t=open(f,encoding='latin-1',newline='').read(); a='#define FABLE_RETAIL_CMODEBASE_CTOR\n'; k=t.replace('\r\n','\n'); assert k.count(a)==1,r; k=k.replace(a,a+LT_); open(f,'w',encoding='latin-1',newline='').write(k.replace('\n','\r\n' if '\r\n' in t else '\n'))
