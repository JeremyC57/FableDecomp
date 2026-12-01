// Callee respell (wfn4 F-WH4B-AF-2): the member destructor 0x00739DD0 was the stand-in free function ?DestructFirstMember_00739dd0@@YIXPAX@Z; it is
//   the implicit ??1CAnimFilterOf2Groups@@UAE@XZ (FableWin.pdb, one PDB; landed self of 0x00739DD0) of the Ego_r.pdb member
//   `CAnimFilterOf2Groups Filter` at +0x20, called qualified on engine/CAnimFilterOf2Groups.h (the class declares no destructor: VC7.1
//   emits the implicit one as a COMDAT, the landed 0x00739DD0 form). FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27: the base ??_G this TU
//   then emits is retail's size-optimised copy 0x0041CCE4. The optimisation pragma follows the includes (F519-3).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#include "fable_string.h"
#include "engine/CAnimFilterOf2Groups.h"
#pragma optimize("t", on)
extern void __fastcall CModeCrouch_Destruct(void* mode);
void* __fastcall CModeCrouch_CompositeScalarDeletingDestructor(void* mode, int, unsigned int flags)
{
    reinterpret_cast<CAnimFilterOf2Groups*>(static_cast<unsigned char*>(mode) + 32)->CAnimFilterOf2Groups::~CAnimFilterOf2Groups();
    ((CCharString*)(static_cast<unsigned char*>(mode) + 28))->~CCharString();
    CModeCrouch_Destruct(mode);
    if (flags & 1)
        operator delete(mode);
    return mode;
}
