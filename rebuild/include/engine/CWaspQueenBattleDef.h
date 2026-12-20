#ifndef FABLE_ENGINE_CWASPQUEENBATTLEDEF_RETAIL_H
#define FABLE_ENGINE_CWASPQUEENBATTLEDEF_RETAIL_H
// New header (LF19, kit LF19_DEFTRANSFER_1, row 0x004E39A2 CWaspQueenBattleDef::Transfer). Only the generated pad model
// engine/_quarantine/CWaspQueenBattleDef.h existed (guard not reused; base flattened into pads). RTTI .?AVCWaspQueenBattleDef@@ :
// CParentDefClassBase : CDefClassBase : CDefPointeeBase : CResource, vftable 0x01242DD4 (slot 18 Transfer 0x004E39A2, 19 Copy 0x004E468B,
// 20 GetSizeofClass 0x004E399E). Members: Ego_r.pdb names / order (struct_layouts_egor.tsv, sizeof 68 with a 0x3D Dinkumware base):
// NumFramesPauseBetweenAttacks at retail +0x3C (long, read by Transfer 0x004E39A2 through CPersistContext::Transfer<long> 0x00431102) after
// the 0x39-byte retail CParentDefClassBase (as CAbilityTrackLevelDef); sizeof 0x40. The virtual overrides are the Ego_r.pdb / FableWin.pdb
// spellings (?Transfer@CWaspQueenBattleDef@@UAEXAAVCPersistContext@@@Z ...). Needs FABLE_RETAIL_DEF_CLASS_BASE.
#include <stddef.h>
#include "rebuild_abi.h"
#include "engine/CParentDefClassBase.h"
class CPersistContext;
class CWaspQueenBattleDef : public CParentDefClassBase {
public:
    virtual void Transfer(CPersistContext&);                             // slot 18 (0x004E39A2)
    virtual void Copy(const CDefClassBase*);                             // slot 19 (0x004E468B)
    virtual unsigned long GetSizeofClass();                              // slot 20 (0x004E399E)
    long NumFramesPauseBetweenAttacks;                                   // +0x3C
};
FABLE_STATIC_ASSERT(offsetof(CWaspQueenBattleDef, NumFramesPauseBetweenAttacks) == 0x3c);
FABLE_STATIC_ASSERT(sizeof(CWaspQueenBattleDef) == 0x40);
#endif // FABLE_ENGINE_CWASPQUEENBATTLEDEF_RETAIL_H
