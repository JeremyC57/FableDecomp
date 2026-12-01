// Callee respell (wfn4 F-WH4B-AF-2): the member destructor 0x00739DD0 was the stand-in free function ?DestructMember_00739dd0@@YIXPAX@Z; it is
//   the implicit ??1CAnimFilterOf2Groups@@UAE@XZ (FableWin.pdb, one PDB; landed self of 0x00739DD0) of the Ego_r.pdb member
//   `CAnimFilterOf2Groups Filter` at +0x2C, called qualified on engine/CAnimFilterOf2Groups.h (the class declares no destructor: VC7.1
//   emits the implicit one as a COMDAT, the landed 0x00739DD0 form). FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27: the base ??_G this TU
//   then emits is retail's size-optimised copy 0x0041CCE4. The optimisation pragma follows the includes (F519-3).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#include "fable_string.h"
#include "engine/CAnimFilterOf2Groups.h"
#pragma optimize("t", on)
// Naming (NF423 gen, 2026-11-25): the callee 0x008D71D0 now binds its PDB spelling ??1CModeSitBase@NCreatureMode@@UAE@XZ (the T1 tracker target; the self row's
//   Leaf / PDB name sets), called qualified on a declaration of the class (no body, no layout); was the free stand-in ?CModeSitChairSleeping_Destruct@@YIXPAX@Z.
namespace NCreatureMode { class CModeSitBase { public: virtual ~CModeSitBase(); }; }
void* __fastcall CModeSitChairSleeping_CompositeScalarDeletingDestructor(void* mode, int, unsigned int flags)
{
    reinterpret_cast<CAnimFilterOf2Groups*>(static_cast<unsigned char*>(mode) + 44)->CAnimFilterOf2Groups::~CAnimFilterOf2Groups();
    reinterpret_cast<NCreatureMode::CModeSitBase*>(mode)->NCreatureMode::CModeSitBase::~CModeSitBase();
    if (flags & 1)
        operator delete(mode);
    return mode;
}
