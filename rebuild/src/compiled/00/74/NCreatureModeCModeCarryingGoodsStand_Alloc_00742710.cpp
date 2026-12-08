// NCreatureMode::CModeCarryingGoodsStand::Alloc(CThing& thing) -- the mode registry factory: a new CModeCarryingGoodsStand for `thing` (operator new(0x74) 0x00BFEA1A,
//   null-checked, then the constructor 0x0073FCE0), returned as its CTCCreatureModeManager::CModeBase
// Leaf: ?Alloc@CModeCarryingGoodsStand@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00742710, 31 bytes: push esi ; push 0x74 ; mov esi,ecx ; call operator new ; add esp,4 ; test eax,eax ; je N ;
//   push esi ; mov ecx,eax ; call CModeCarryingGoodsStand::CModeCarryingGoodsStand(CThing&) ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
// Identity: Ego_r.pdb 0x007557B0 + FableWin.pdb 0x024B9230 ?Alloc@CModeCarryingGoodsStand@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z
//   (public static __fastcall), referenced by the mode registry CTCCreatureModeManager::RegisterModes 0x0073B130 (landed, binding line).
//   Constructor ??0CModeCarryingGoodsStand@NCreatureMode@@QAE@AAVCThing@@@Z (Ego_r 0x00526AD0 + FableWin 0x01DD6440; user-declared public in both PDBs' type
//   records), the row 0x0073FCE0 as respelt by run uCG (agent BEH64).
// Model (the 0x007426F0 CModeCarryingPlateStand Alloc form): CModeCarryingGoodsStand has no shared header; it derives from its RTTI direct base
//   (ghidra_out/rtti_bases.tsv .?AVCModeCarryingGoodsStand@NCreatureMode@@ : CModeStandBase@0 : CTCCreatureModeManager::CModeBase), declared on the shared
//   engine/CModeStandBase.h (FABLE_RETAIL_CMODESTANDBASE) over the containers-free view of engine/CTCCreatureModeManager.h
//   (FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS). Declared: the ctor, the GetType override (CModeBase slot 1 is pure) and Alloc; own members
//   opaque. No cast: CModeBase is at offset 0.
// Unit (agent BEH64): lands with or after the ctor respell of row 0x0073FCE0 in run uCG, which until then defines the old spelling.
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#define FABLE_RETAIL_CMODESTANDBASE
#include "engine/CTCCreatureModeManager.h"
#include "engine/CModeStandBase.h"
namespace NCreatureMode {
class CModeCarryingGoodsStand : public CModeStandBase {
public:
    CModeCarryingGoodsStand(CThing& thing);          // 0x0073FCE0
    virtual unsigned long GetType() const;
    static CTCCreatureModeManager::CModeBase* __fastcall Alloc(CThing& thing);
private:
    unsigned char Members[0x74 - sizeof(CModeStandBase)];   // sizeof(CModeCarryingGoodsStand) = 0x74
};
CTCCreatureModeManager::CModeBase* __fastcall CModeCarryingGoodsStand::Alloc(CThing& thing)
{
    return new CModeCarryingGoodsStand(thing);
}
}