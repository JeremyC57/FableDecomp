# hdr3.py: on top of edits3.patch: implicit-destructor opt-ins in the three CModeDragon* headers, and the rows of the kit use the headers for these classes
import glob,re
I='rebuild/include/engine/NCreatureMode_'
def sub(p,o,n):
    s=open(p,newline='').read(); assert s.count(o)==1,(p,o,s.count(o)); open(p,'w',newline='').write(s.replace(o,n))
NOTE='''#ifndef FABLE_RETAIL_%s_IMPLICIT_DTOR
    // Retail opt-in (editor ED2, 2026-12-23, row%s): both PDBs flag this destructor as compiler-generated (tpi_flags.py: COMPGEN in Ego_r and
    // FableWin), and %s stores no table of its own class. Defined, the class declares none. No layout change.
    virtual ~%s();
#endif
'''
sub(I+'CModeDragonFlyingBase.h','    virtual ~CModeDragonFlyingBase();\n',NOTE%('CMODEDRAGONFLYINGBASE','s 0x00742FD0, 0x00743780 and the constructors of the derived modes','retail\'s 0x00742FD0','CModeDragonFlyingBase'))
sub(I+'CModeDragonFlyingBase.h','    CModeDragonFlyingBase(CThing& thing);\n','''#ifdef FABLE_RETAIL_CMODEDRAGONFLYINGBASE_INLINE_CTOR
    // Retail opt-in (editor ED2, 2026-12-23, rows 0x00743780, 0x007437C0, 0x007438A0, 0x008DDFB0): FableWin ??0CModeDragonFlyingBase@NCreatureMode@@QAE@AAVCThing@@@Z (0x024BFB00); retail has it
    // expanded in the constructors of the derived modes (0x007437C0: CModeBase 0x0073EAC0, then the spline). Needs FABLE_RETAIL_CMODEBASE_CTOR.
    CModeDragonFlyingBase(CThing& thing) : CTCCreatureModeManager::CModeBase(thing) { }
#else
    CModeDragonFlyingBase(CThing& thing);
#endif
''')
sub(I+'CModeDragonFlying.h','    virtual ~CModeDragonFlying();\n',NOTE%('CMODEDRAGONFLYING',' 0x00743000','retail\'s 0x00743000','CModeDragonFlying'))
sub(I+'CModeDragonStrafeBurninate.h','    virtual ~CModeDragonStrafeBurninate();\n',NOTE%('CMODEDRAGONSTRAFEBURNINATE','s 0x00743990, 0x008E1580','slot 0 of table 0x01268718 (0x00743A40, the destructor expanded)','CModeDragonStrafeBurninate'))
P=lambda a:glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]
L=lambda *f:''.join('#define FABLE_RETAIL_%s\n'%x for x in f)
B='#include "fable_string.h"\n'
def row(a,defs,inc,cuts,fix=()):
    p=P(a); s=open(p,newline='').read(); assert s.count(B)==1; s=s.replace(B,L(*defs)+B)
    for o,n in cuts:
        k=len(re.findall(o,s,re.S|re.M)); assert k==1,(a,o[:50],k); s=re.sub(o,lambda m:n,s,flags=re.S|re.M)
    for x in ('engine/CCardinalSpline.h','engine/C3DVector.h'): s=s.replace('#include "%s"\n'%x,'')
    s=s.replace('#include "engine/CAnimFilterOfGroup.h"\n','#include "engine/CAnimFilterOfGroup.h"\n#include "engine/%s"\n'%inc) if inc not in s else s
    s=re.sub(r'\n{3,}','\n\n',s); open(p,'w',newline='').write(s)
BASE=r'^(struct|class) (__declspec\(novtable\) )?CModeDragonFlyingBase .*?^\};\n'
row('00742fd0',['CMODEDRAGONFLYINGBASE_IMPLICIT_DTOR'],'NCreatureMode_CModeDragonFlyingBase.h',[(r'^namespace NCreatureMode \{\n(struct|class) (__declspec\(novtable\) )?CModeDragonFlyingBase .*?^\};\n+\}\n','')])
row('00743780',['CMODEDRAGONFLYINGBASE_IMPLICIT_DTOR','CMODEDRAGONFLYINGBASE_INLINE_CTOR'],'NCreatureMode_CModeDragonFlyingBase.h',[(r'^namespace NCreatureMode \{\n(struct|class) (__declspec\(novtable\) )?CModeDragonFlyingBase .*?^\};\n+\}\n','')])
row('00743000',['CMODEDRAGONFLYINGBASE_IMPLICIT_DTOR','CMODEDRAGONFLYING_IMPLICIT_DTOR'],'NCreatureMode_CModeDragonFlying.h',[(r'^class CCreatureActionBase;\n+namespace NCreatureMode \{\n+struct (__declspec\(novtable\) )?CModeDragonFlyingBase .*?^\};\n+struct (__declspec\(novtable\) )?CModeDragonFlying .*?^\};\n+\}\n','')])
row('007437c0',['CMODEDRAGONFLYINGBASE_IMPLICIT_DTOR','CMODEDRAGONFLYINGBASE_INLINE_CTOR'],'NCreatureMode_CModeDragonFlying.h',[(r'^typedef CTCCreatureModeManager::CModeBase CModeBase;\n',''),(r'^class CCreatureActionBase;\nstruct SCountBlock;\n#include "engine/CCountedPointer.h"\n',''),(BASE,''),(r'^struct CModeDragonFlying .*?^\};\n','')])
for a in ('007438a0','008ddfb0'): row(a,['CMODEDRAGONFLYINGBASE_IMPLICIT_DTOR','CMODEDRAGONFLYINGBASE_INLINE_CTOR'],'NCreatureMode_CModeDragonFlyingBase.h',[(BASE,'')])
for a in ('00743990','008e1580'):
    row(a,['CMODEDRAGONSTRAFEBURNINATE_IMPLICIT_DTOR'],'NCreatureMode_CModeDragonStrafeBurninate.h',[(r'^class CModeDragonStrafeBurninate : .*?^\};\n',''),(r'^#include "engine/NCreatureMode_CModeDragonFlying.h"\n','#include "engine/NCreatureMode_CModeDragonStrafeBurninate.h"\n'),
     (r'^//   The class itself stays local: .*?holds it expanded\.\n','//   The class declares no destructor (opt-in): both PDBs flag it as compiler-generated, and slot 0 of table 0x01268718 (0x00743A40) holds it expanded.\n'),
     (r'CModeDragonFlying, CModeBase, CIntelligentPointer, CCharString and CAnimFilterOfGroup from engine/','CModeDragonStrafeBurninate, CModeDragonFlying, CModeBase, CIntelligentPointer, CCharString and CAnimFilterOfGroup from engine/')])
