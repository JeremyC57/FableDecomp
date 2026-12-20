#ifndef FABLE_ENGINE_CBOASTINGPODIUMDEF_RETAIL_H
#define FABLE_ENGINE_CBOASTINGPODIUMDEF_RETAIL_H
// New header (LF19, kit LF19_DEFTRANSFER_1, row 0x004DE772 CBoastingPodiumDef::Transfer). Only the generated pad model
// engine/_quarantine/CBoastingPodiumDef.h existed (guard FABLE_ENGINE_CBOASTINGPODIUMDEF_H, not reused; base flattened into pads).
// RTTI .?AVCBoastingPodiumDef@@ : CSubDefClassBase : CDefClassBase : CDefPointeeBase : CResource, vftable 0x0123BF0C (slot 18 Transfer
// 0x004DE772, 19 Copy 0x004E0A4E, 20 GetSizeofClass 0x004D46F5). Members: Ego_r.pdb names / order (struct_layouts_egor.tsv, sizeof 44):
// HeroOnPodiumRadius +0x28 (float, read by Transfer 0x004DE772 through CPersistContext::Transfer<float> 0x00431061); sizeof 0x2C
// (as CWifeDef / CCoinGameObstacleDef over the packed 0x25-byte def base). The virtual overrides are the Ego_r.pdb / FableWin.pdb
// spellings (?Transfer@CBoastingPodiumDef@@UAEXAAVCPersistContext@@@Z ...). Needs FABLE_RETAIL_DEF_CLASS_BASE.
#include <stddef.h>
#include "rebuild_abi.h"
#include "engine/CSubDefClassBase.h"
class CPersistContext;
class CBoastingPodiumDef : public CSubDefClassBase {
public:
    virtual void Transfer(CPersistContext&);                             // slot 18 (0x004DE772)
    virtual void Copy(const CDefClassBase*);                             // slot 19 (0x004E0A4E)
    virtual unsigned long GetSizeofClass();                              // slot 20 (0x004D46F5)
    float HeroOnPodiumRadius;                                            // +0x28
};
FABLE_STATIC_ASSERT(offsetof(CBoastingPodiumDef, HeroOnPodiumRadius) == 0x28);
FABLE_STATIC_ASSERT(sizeof(CBoastingPodiumDef) == 0x2c);
#endif // FABLE_ENGINE_CBOASTINGPODIUMDEF_RETAIL_H
