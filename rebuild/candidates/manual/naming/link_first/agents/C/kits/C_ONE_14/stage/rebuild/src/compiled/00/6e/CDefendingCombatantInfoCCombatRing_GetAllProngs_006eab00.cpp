// CDefendingCombatantInfo::CCombatRing::GetAllProngs(vector<CProng*>& prongs) -- append the address of every prong of this combat ring to the caller's vector
// Leaf: ?GetAllProngs@CCombatRing@CDefendingCombatantInfo@@QAEXAAV?$vector@PAVCProng@CDefendingCombatantInfo@@V?$allocator@PAVCProng@CDefendingCombatantInfo@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006EAB00, 81 bytes, thiscall, `ret 4`.
// Identity (proven): Ego_r.pdb CDefendingCombatantInfo::CCombatRing (RotationAngle, DeltaRotation, Index, RingThickness,
//   Prongs vector<CProng> +0x10) with 0x1C-byte CProng elements (POccupier CIntelligentPointer at +0x14); the PDB's two
//   vector<CProng*>& collectors are GetAllFreeProngs then GetAllProngs in donor order, and retail has the free-prong filter
//   (IS_THING_ALIVE on +0x14) at 0x006EAA90 right before this unfiltered copy. The catalog label
//   "CMusicManager::ResetMusicEntriesOffsets" is propagated (that PDB function takes no argument).
// Callees: vector<CProng*>::_M_insert_overflow(pos, x, __true_type, 1, true) 0x006F25A0 (both collectors call it).
// Shape: STLport push_back inlined over a plain iterator loop (end re-read each pass); `&*it` is an rvalue, so VC7.1 homes it in the
//   dead `prongs` argument slot, and the empty __true_type temporary shares that slot.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_CCOMBATRING_GETALLPRONGS_ONE
#include "engine/CDefendingCombatantInfo.h"
#include "stlport/fable_containers.h"

void CDefendingCombatantInfo::CCombatRing::GetAllProngs(std::vector<CProng*>& prongs)
{
    for (std::vector<CProng>::iterator it = Prongs.begin(); it != Prongs.end(); ++it)
        prongs.push_back(&*it);
}
