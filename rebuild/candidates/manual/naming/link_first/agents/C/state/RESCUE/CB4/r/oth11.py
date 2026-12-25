exec(open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/r/oth3.py').read().split("put('009e43b0'")[0])
open(K+'hdr/CCreatureAction_MagicBlast.h','w').write('''#ifndef FABLE_ENGINE_CCREATUREACTION_MAGICBLAST_H
#define FABLE_ENGINE_CCREATUREACTION_MAGICBLAST_H
// CCreatureAction_MagicBlast (class table 0x0129935C, 70 slots; own slots 0 0x009821E0, 3 PerformAction 0x00842FD0, 11 Clone 0x009826A0).
// Type record and function names: Ego_r.pdb and FableWin.pdb (Ego_r.pdb size 0xbc, PEnemy +0xb4; in Fable.exe the base has 0xa8 bytes).
// Needs FABLE_RETAIL_BASE_OBJECT, FABLE_RETAIL_CCREATUREACTIONBASE and FABLE_RETAIL_CINTELLIGENTPOINTER.
#include "engine/CCreatureActionBase.h"
#include "engine/CIntelligentPointer.h"
class CThingCreatureBase;
class CCreatureAction_MagicBlast : public CCreatureActionBase {
public:
    CCreatureAction_MagicBlast(CThingCreatureBase& owner, const CThingCreatureBase& enemy);   // 0x00982150
#ifdef FABLE_RETAIL_CCREATUREACTION_MAGICBLAST_COPYCTOR_DECL   // compiler-made in the PDBs; the row 0x009826D0 writes it out
    CCreatureAction_MagicBlast(const CCreatureAction_MagicBlast& other);
#endif
    virtual void PerformAction();                                        // slot 3 0x00842FD0
    virtual CCreatureActionBase* Clone() const;                          // slot 11 0x009826A0
private:
    CIntelligentPointer<const CThingCreatureBase> PEnemy;                // +0xa8
};
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_MagicBlast) == 0xb0);
#endif // FABLE_ENGINE_CCREATUREACTION_MAGICBLAST_H
''')
H='''#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_ANIMCTOR
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CSoundPair.h"
#include "engine/CCreatureAction_MagicBlast.h"

namespace {
// Scaffolding, not retail: with one expanded use VC7.1 expands the implicit destructor in the deleting destructor 0x009821E0 of the class table too, as Fable.exe has it.
void KillOne(CCreatureAction_MagicBlast* action) { action->CCreatureAction_MagicBlast::~CCreatureAction_MagicBlast(); }
}

'''
put('00982150','??0CCreatureAction_MagicBlast@@QAE@AAVCThingCreatureBase@@ABV1@@Z',H+'''CCreatureAction_MagicBlast::CCreatureAction_MagicBlast(CThingCreatureBase& owner, const CThingCreatureBase& enemy)
    : CCreatureActionBase(owner, -1.0f, 1.0f, GetRandomAnimFromName(owner, "STANDARD_CAST"), CSoundPair(), 0, 0)
    , PEnemy(&enemy)
{
}
''')
put('009826d0','??0CCreatureAction_MagicBlast@@QAE@ABV0@@Z',H.replace('#include "fable_compiler.h"','#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY\n#define FABLE_RETAIL_CCREATUREACTIONBASE_COPYCTOR\n#define FABLE_RETAIL_CCREATUREACTION_MAGICBLAST_COPYCTOR_DECL\n#include "fable_compiler.h"',1).replace('#define FABLE_RETAIL_CCREATUREACTIONBASE_ANIMCTOR\n','').replace('#include "engine/CSoundPair.h"\n','')+'''CCreatureAction_MagicBlast::CCreatureAction_MagicBlast(const CCreatureAction_MagicBlast& other)
    : CCreatureActionBase(other)
    , PEnemy(other.PEnemy)
{
}
''')
open(K+'src/009821e0.cpp','w').write('''// CCreatureAction_MagicBlast's deleting destructor: slot 0 of the class table 0x0129935C.
// Leaf: ??_GCCreatureAction_MagicBlast@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009821E0, length 43 bytes (+ int3 padding).
// Evidence: Ego_r.pdb and FableWin.pdb; the implicit destructor (PEnemy +0xA8, then the base 0x00693EF0) is expanded in it.
// Thin row: the function stands in the unit of 0x00982150, which writes the class table; no code of its own here.
#include "../src/compiled/00/98/CCreatureActionMagicBlast_CCreatureActionMagicBlast_00982150.cpp"
''')
