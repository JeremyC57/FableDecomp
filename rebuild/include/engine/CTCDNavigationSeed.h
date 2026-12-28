#ifndef FABLE_ENGINE_CTCDNAVIGATIONSEED_H
#define FABLE_ENGINE_CTCDNAVIGATIONSEED_H
// CTCDNavigationSeed (chunk 864, row 0x0050A650 CWorldMap::GetMapNavigationAreaInit): Ego_r.pdb struct_layouts_egor.tsv
// `CTCDNavigationSeed 12 0` -- no members of its own over the 0xC CTCDriverBase (labels: ctor 0x004D41F6, Alloc 0x004D858D,
// StatGetClassTypeName 0x004D41DF, GetClassTypeName 0x004D4212, the slot-28 driver-type virtual 0x004D4222 `cmp [esp+4],15h ; sete al`,
// scalar deleting dtor 0x004D85AA). Interface type TCI_NAVIGATION_SEED = 88 (engine/ETCInterfaceType.h); driver type 21 (0x15),
// the value 0x004D4222 compares with and the rough-area TCD scan 0x005185F0 pushes (`push 15h`).
#include "engine/CTCDriverBase.h"
#include "engine/ETCInterfaceType.h"
#ifdef FABLE_RETAIL_VT_CTCDNAVIGATIONSEED
class CCharString; enum ETCInterfaceType;
#endif
class CTCDNavigationSeed : public CTCDriverBase {
#ifdef FABLE_RETAIL_VT_CTCDNAVIGATIONSEED
// Off by default. Every virtual function of the class, in the order of the FableWin.pdb class record. Declarations only.
public:
    CTCDNavigationSeed(CThing &);
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual bool IsDriverType(long) const;
    virtual void CreateAdditionalTCs();
    virtual bool IsComponentSerialisable() const;
#endif
public:
    static ETCInterfaceType __fastcall StatGetInterfaceType() { return TCI_NAVIGATION_SEED; }
#ifdef FABLE_RETAIL_CTCDNAVIGATIONSEED_VSLOTS
// agentFAM05 (2026-11-11): retail virtual override this declaration lacks, declaration only (needs the polymorphic FABLE_RETAIL_CTCBASE; no layout
// change). Slot 23 of the TLC vtable 0x0123B944 (agentFAM03 proof, re-verified by agentFAM05); spelling from the Ego_r / FableWin name sets.
#ifndef FABLE_RETAIL_VT_CTCDNAVIGATIONSEED
    virtual bool IsComponentSerialisable() const;                        // slot 23 0x004D422F
#endif
#endif // FABLE_RETAIL_CTCDNAVIGATIONSEED_VSLOTS
#ifdef FABLE_RETAIL_CTCD_STATGETDRIVERTYPE
    static unsigned long __fastcall StatGetDriverType() { return 21; }
#endif
#ifdef FABLE_RETAIL_CTCDNAVIGATIONSEED_DRIVERSLOTS
// agentFAM13 (2026-11-12): CTCDriverBase virtuals this driver overrides but this declaration lacks (TLC vtable slot 28 IsDriverType,
// slot 29 CreateAdditionalTCs, as engine/CTCDriverBase.h); spellings from the Ego_r / FableWin name sets. Declaration only.
public:
#ifndef FABLE_RETAIL_VT_CTCDNAVIGATIONSEED
    virtual bool IsDriverType(long type) const;
#endif
#ifndef FABLE_RETAIL_VT_CTCDNAVIGATIONSEED
    virtual void CreateAdditionalTCs();
#endif
#endif // FABLE_RETAIL_CTCDNAVIGATIONSEED_DRIVERSLOTS
#ifdef FABLE_RETAIL_CTCDNAVIGATIONSEED_CONSTRUCT
private:
    void Construct(const C3DVector& position);                           // 0x00778D60; private in both PDBs
#endif
#ifdef FABLE_RETAIL_CTCDNAVIGATIONSEED_CREATE
// Opt-in (row 0x00778DE0): the function that makes a navigation seed thing; public in both PDBs.
public:
    static CThing* FABLE_FASTCALL Create(long def_index, const C3DVector& position);   // 0x00778DE0
#endif
};
FABLE_STATIC_ASSERT_AT(29, sizeof(CTCDNavigationSeed) == 0xc);
#endif
