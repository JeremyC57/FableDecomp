// CAIStateGroup_MinionSitAtSchool::AllocChairSittingMode() const -- picks the chair sitting mode at random: half the time a studious sit (CModeSitChairStudious on the creature), otherwise the CAIStateGroup_UsesSeat default
// Leaf: ?AllocChairSittingMode@CAIStateGroup_MinionSitAtSchool@@MBEPAVCModeSitBase@NCreatureMode@@XZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0090F7D0, 96 bytes (+ int3 padding), thiscall virtual (slot 15), `ret`.
// Identity (proven): Ego_r.pdb ?AllocChairSittingMode@CAIStateGroup_MinionSitAtSchool@@MBEPAVCModeSitBase@NCreatureMode@@XZ
//   (0x009345D0); the label agrees. RTTI: CAIStateGroup_MinionSitAtSchool : CAIStateGroup_MinionSitOnSeatBase : CAIStateGroup_UsesSeat.
// Callees: CAIStateGroupBase::GetPWorldSeed() const 0x008FCFD0, GFROR13(unsigned long) 0x00497890 (Ego_r.pdb, __fastcall),
//   CAIStateGroup_UsesSeat::AllocChairSittingMode() const 0x00938280 (tail `jmp`), operator new(unsigned int) 0x00BFEA1A,
//   NCreatureMode::CModeSitChairStudious::CModeSitChairStudious(CThing&) 0x00910830 (Ego_r.pdb; 0x48 bytes per `push 48h`).
// Shape: GFRandom (Ego_r.pdb, inlined: LCG step 0x24A1/0x24DF, ROR13, modulo 2) into a named choice, then a zero `mode`
//   local declared after it (the `xor ecx,ecx ; sub eax,ecx` switch base and the default `mov eax,ecx`); each case
//   assigns `mode` and breaks.
// Classes: engine/CAIStateGroup_MinionSitAtSchool.h over engine/CAIStateGroupBase.h (account C, 2026-12-26); before, a local model.
// CAIStateGroupBase (RTTI: : CBaseClass): vptr +0, PBrain +4, ScriptAIPriority +8, Name +0xC, Terminated +0x10, Priority
// +0x11, Enabled +0x12 (0x14 bytes). CAIBrain::Creature +0x18 (engine/CAIBrain.h agrees). CThing (retail): UsingComponents
// bitset<274> +0x20, Components CVectorMap +0x44, Dead bit 0 of +0x91 (Ego_r +0xA1 minus 0x10: bitset, CVectorMap, list).
// Getter identities (Ego_r.pdb donor order = retail order 0x008FCF40..0x008FD010): Terminate 0x008FCF40, PeekWorld
// 0x008FCFA0, GetWorld 0x008FCFC0, GetPWorldSeed 0x008FCFD0, PeekThingSearchTools 0x008FD000, IsStopping 0x008FD010.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_USESSEAT_VIRTUALS_PASS27
#define FABLE_RETAIL_CAISTATEGROUP_MINIONSITONSEATBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_MINIONSITONSEATBASE_REAL_POWNER
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_MinionSitAtSchool.h"

long __fastcall GFROR13(unsigned long value);   // 0x00497890
inline unsigned long GFRandom(unsigned long range, unsigned long* seed)
{
    *seed = *seed * 0x24A1 + 0x24DF;
    *seed = GFROR13(*seed);
    return *seed % range;
}
namespace NCreatureMode {
class CModeSitBase { public:
    virtual ~CModeSitBase();
};
class CModeSitChairStudious : public CModeSitBase { public:     // 0x48 bytes
    CModeSitChairStudious(CThing& thing);               // 0x00910830
    unsigned char _pad04[0x48 - 0x04];
};
}

NCreatureMode::CModeSitBase* CAIStateGroup_MinionSitAtSchool::AllocChairSittingMode() const
{
    unsigned long choice = GFRandom(2, GetPWorldSeed());
    NCreatureMode::CModeSitBase* mode = 0;
    switch (choice) {
    case 0:
        mode = new NCreatureMode::CModeSitChairStudious(GetCreature());
        break;
    case 1:
        mode = CAIStateGroup_UsesSeat::AllocChairSittingMode();
        break;
    }
    return mode;
}
