import os,sys; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
for a,c,h,ms in (('0045d57d','CCameraManagerSetDef','',('CameraManagerMain','CameraManagerCombat','CameraManagerPCMain','CameraManagerPCCombat')),('004e6cc6','CAreaOfEffectAttackDef','#define FABLE_RETAIL_CCHARSTRING\n#include "fable_string.h"\n',('TrapIndex','ExplosionIndex','ObstructionRadius','ObstructionLifeTime'))):
    sw='FABLE_RETAIL_%s_ASSIGN'%c.upper()
    p='rebuild/include/engine/%s.h'%c; t,n=rd(p)
    if sw not in t:
        i=t.index('};\nFABLE_STATIC_ASSERT_AT('); t=t[:i]+'''#ifdef %s
    // Opt-in (row 0x%s): ??4%s@@QAEAAV0@ABV0@@Z, compiler-generated in the type records of Ego_r.pdb and FableWin.pdb. The row
    // writes the member-wise body out as an inline function. Declaration only; no layout change.
public: %s& operator=(const %s& other);
#endif
'''%(sw,a.upper(),c,c,c)+t[i:]; wr(p,t,n)
    wr(path(a),'''// %s::operator=(const %s&) -- the base assignment, then the four members in declaration order
// Leaf: ??4%s@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe @ 0x%s, 45 bytes. Callee: CParentDefClassBase::operator= 0x00431ED0.
// Members: %s (+0x3C..+0x48).
// Name: Ego_r.pdb / FableWin.pdb, whose type records flag it compiler-generated; so it is inline (pick-any) here and its body is written
//   out. The only caller is %s::Copy (a tail jump). Was a stand-in named after the address.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define %s
%s#include "engine/%s.h"

inline %s& %s::operator=(const %s& other)
{
    CParentDefClassBase::operator=(other);
%s    return *this;
}

namespace {
// Fidelity: scaffolding, not retail: takes the address, so that VC7.1 emits the inline function. Never called.
typedef %s& (%s::*TAssign)(const %s&);
TAssign ReferenceAssign()
{
    return &%s::operator=;
}
}
'''%(c,c,c,a.upper(),', '.join(ms),c,sw,h,c,c,c,c,''.join('    %s = other.%s;\n'%(m,m) for m in ms),c,c,c,c),'\n')
t,n=rd(path('004da6c8'))
if 'inline NHit' not in t:
    t=t.replace('Was the made-up ~CHitLocation_004da6c8.','Was the made-up ~CHitLocation_004da6c8.\n//   Both type records flag it compiler-generated: it is inline (pick-any) here, with an empty body.',1)
    t=t.replace('\nNHitLocations::CHitLocation::~CHitLocation()\n{\n}\n','''
inline NHitLocations::CHitLocation::~CHitLocation()
{
}

namespace {
// Fidelity: scaffolding, not retail: destroys an object, so that VC7.1 emits the inline function. Never called.
void EmitCHitLocationDestructor(NHitLocations::CHitLocation* p)
{
    p->NHitLocations::CHitLocation::~CHitLocation();
}
}
'''); wr(path('004da6c8'),t,n)
