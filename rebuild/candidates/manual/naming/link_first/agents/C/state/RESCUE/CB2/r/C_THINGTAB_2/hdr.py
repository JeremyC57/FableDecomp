#!/usr/bin/env python3
# hdr.py [TREE] : writes inc/engine/CThingCreatureBase.h from the tree's present header (C_ACTION_12 and C_AISTATE_6 change it too: run again on the head)
import sys
S='/tmp/claude-0/s/912842151751/scratchpad/'; W=(sys.argv[1] if len(sys.argv)>1 else S+'wt_cb2_h')+'/rebuild/include/engine/'; O=S+'lanes/CB2/r/C_THINGTAB_2/inc/engine/'
def ed(name,reps):
    t=open(W+name).read()
    for a,b in reps:
        assert t.count(a)==1,(name,a[:60],t.count(a)); t=t.replace(a,b)
    open(O+name,'w').write(t)
P='#ifdef FABLE_RETAIL_CTHINGCREATUREBASE_'
ed('CThingCreatureBase.h',[
('class CThingCreatureBase : public CThingGameObject {\n#if',P+'''TYPED_MEMBERS
#include "boost/scoped_ptr.h"
#include "stlport/fable_containers.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CThingBodyReorienter.h"
#endif
class CThingCreatureBase : public CThingGameObject {
#if'''),
('    unsigned char CombatCollisionDebugGraphics[12];\nprotected:\n',P+'''TYPED_MEMBERS
    std::vector<CEnginePrimitiveHandle> CombatCollisionDebugGraphics;    // the types of both PDBs (account C, 2026-12-26, rows 0x00666090 / 0x006661B0)
#else
    unsigned char CombatCollisionDebugGraphics[12];
#endif
protected:
'''),
('    unsigned char BodyReorienter[4];\n    unsigned char CombatDebugGraphics[12];\n',P+'''TYPED_MEMBERS
    boost::scoped_ptr<CThingBodyReorienter> BodyReorienter;
    std::vector<CEnginePrimitiveHandle> CombatDebugGraphics;
#else
    unsigned char BodyReorienter[4];
    unsigned char CombatDebugGraphics[12];
#endif
'''),
('};\nFABLE_STATIC_ASSERT_AT(434,',P+'''OVERRIDES
    // Opt-in (account C, 2026-12-26, rows 0x00666090 / 0x006661B0): the overrides of the class table 0x0125AC0C (90 slots) that have no switch of
    // their own above; with FABLE_RETAIL_CTHING_ORIGINAL_VTABLE, _ONDIE, _ONKILL, _SAVE, _WORLDUPDATE, _LEVELSCRIPT, _CONSTRUCT and _ONCOLLISION
    // the table is whole. Slots from Fable.exe, spellings and access from both PDBs. Declarations only, no layout change.
public:
    virtual ~CThingCreatureBase();                                       // 0x006661B0 (written in both PDBs, public)
    virtual void CopyGameState(const CThing&);                           // slot 7, 0x006619D0
    virtual void DrawUpdate(const CInterpolationInfo*);                  // slot 26, 0x00661A40
    virtual bool IsHidden() const;                                       // slot 50, 0x0052AB80
    virtual CDefPointer<const class CMaterialDef> PeekPMaterial() const; // slot 58, 0x00662850
    virtual bool IsIndestructible() const;                               // slot 67, 0x00661FC0
    virtual void ForceAnim(long, bool);                                  // slot 68, 0x00663E90
    virtual void ForceAnim(const CCharString&, bool);                    // slot 69, 0x006635D0
    virtual long GetMaterialOnHitByMelee() const;                        // slot 70, 0x00661D00
protected:
#ifndef FABLE_RETAIL_CREATURE_ONCREATE_PASS27
    virtual bool OnCreate();                                             // slot 8, 0x00666310
#endif
public:
#endif
'''+P+'''CTOR
    // Opt-in (rows 0x00666090, 0x00831F80, 0x0052AB20): both PDBs ??0CThingCreatureBase@@QAE@K@Z, written. Declaration only.
public:
    CThingCreatureBase(unsigned long type);                              // 0x00666090
#endif
};
FABLE_STATIC_ASSERT_AT(434,'''),
])
