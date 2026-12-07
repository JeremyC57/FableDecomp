// CAIStateGroup_CreatureGoUnderground::IsRunnable() -- runnable while the creature is not underground
// Leaf: ?IsRunnable@CAIStateGroup_CreatureGoUnderground@@MAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00920710, 18 bytes: mov eax,[ecx+4] ; mov ecx,[eax+0x18] ; call 0x0085F120 ; neg al ; sbb al,al ; inc al ; ret
//   (PBrain +0x04 -> Creature +0x18, the inline CAIStateGroupBase::GetCreature(); NCreatureMode::IsUnderground(const CThing&) __fastcall; `!result`).
// Respell (agent BEH60, 2026-12-07): was ?CAIStateGroup_CreatureGoUnderground_IsRunnable@@YIDPAURN@@@Z (made-up free-function stand-in, char, calling the made-up
//   ?h_920710@@YIDPAX@Z); the PDB spelling (Ego_r 0x009435B0 + FableWin) ?IsRunnable@CAIStateGroup_CreatureGoUnderground@@MAE_NXZ at retail vftable 0x0128A5D8
//   slot 11 (protected virtual). The class has no engine header: declared here as the landed sibling Update 0x00920730 declares it (over the polymorphic
//   CAIStateGroupBase with _MEMBERS / _GETCREATURE and CAIBrain::GetCreature). The callee binds the landed self of 0x0085F120,
//   ?IsUnderground@NCreatureMode@@YI_NABVCThing@@@Z (as 0x0085F3E0 binds it).
// Shape: the if / return false / return true form gives retail's byte-wide `sbb al,al ; inc al`; `return !...` gives `sbb eax,eax ; inc eax`.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CThingAICreature.h"
namespace NCreatureMode { bool __fastcall IsUnderground(const CThing& thing); }   // 0x0085F120 (Ego_r.pdb + FableWin.pdb)

class CAIStateGroup_CreatureGoUnderground : public CAIStateGroupBase {   // RTTI : CAIStateGroupBase
protected:
    virtual bool IsRunnable();              // slot 11 0x00920710 (Ego_r.pdb + FableWin.pdb: protected)
    virtual void Update();                  // slot 12 0x00920730
};

bool CAIStateGroup_CreatureGoUnderground::IsRunnable()
{
    if (NCreatureMode::IsUnderground(GetCreature()))
        return false;
    return true;
}
