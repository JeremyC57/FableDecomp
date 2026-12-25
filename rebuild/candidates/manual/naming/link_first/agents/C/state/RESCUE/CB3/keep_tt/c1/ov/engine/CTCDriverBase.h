#ifndef FABLE_ENGINE_CTCDRIVERBASE_H
#define FABLE_ENGINE_CTCDRIVERBASE_H
// Layout: complete original members from both PDB type records; retail STLport maps use12bytes.
// Evidence: 00783a30/NAMING_EVIDENCE.md; opt-in preserves the previous default.
#ifdef FABLE_RETAIL_CTCBOASTINGCROWDCONTROL
#include "engine/CTCBase.h"
class CEnginePrimitivePrepareInfo;
#ifdef FABLE_RETAIL_VT_CTCDRIVERBASE
class CEnginePrimitivePrepareInfo;
#endif
class CTCDriverBase:public CTCBase {
#ifdef FABLE_RETAIL_VT_CTCDRIVERBASE
// Off by default. Every virtual function of the class, in the order of the FableWin.pdb class record. Declarations only.
public:
    virtual bool IsDriver() const;
    virtual bool IsDriverType(long) const = 0;
    virtual void DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo &);
    virtual void CreateAdditionalTCs();
#endif
public:
 CTCDriverBase(const CTCDriverBase&);
 CTCDriverBase(CThing&);
#ifndef FABLE_RETAIL_VT_CTCDRIVERBASE
 virtual bool IsDriver()const;
#endif
#ifndef FABLE_RETAIL_VT_CTCDRIVERBASE
 virtual bool IsDriverType(long)const;
#endif
#ifndef FABLE_RETAIL_VT_CTCDRIVERBASE
 virtual void DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&);
#endif
#ifndef FABLE_RETAIL_VT_CTCDRIVERBASE
 virtual void CreateAdditionalTCs();
#endif
 virtual ~CTCDriverBase();
 CTCDriverBase& operator=(const CTCDriverBase&);
#ifdef FABLE_RETAIL_CTCDRIVERBASE_VSLOTS
    // agentFAM03 (2026-11-11): retail virtuals missing from this declaration, declaration only (no layout change).
    // Slots: the TLC vtable aligned with the Xbox 360 Test PDB order on TLC-named slots; spellings: Ego_r / FableWin name sets.
public:
#ifndef FABLE_RETAIL_VT_CTCDRIVERBASE
    virtual bool IsDriver() const;  // slot 24, 0x004D3F28
#endif
public:
#ifndef FABLE_RETAIL_VT_CTCDRIVERBASE
    virtual void CreateAdditionalTCs();  // slot 29, 0x004D3F2B
#endif
public:
#endif
};
FABLE_STATIC_ASSERT_AT(28, sizeof(CTCDriverBase)==12);
#else
#include "engine/CTCBase.h"
// Original Ego_r0x19b45; no added storage. Native CTCDExplosion base offsets agree.
#ifdef FABLE_RETAIL_VT_CTCDRIVERBASE
class CEnginePrimitivePrepareInfo;
#endif
class CTCDriverBase : public CTCBase {
#ifdef FABLE_RETAIL_VT_CTCDRIVERBASE
// Off by default. Every virtual function of the class, in the order of the FableWin.pdb class record. Declarations only.
public:
    CTCDriverBase(CThing &);
public:
    virtual bool IsDriver() const;
    virtual bool IsDriverType(long) const = 0;
    virtual void DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo &);
    virtual void CreateAdditionalTCs();
#endif
#ifdef FABLE_ONHIT_TEST_ACCESS
public: 
#ifndef FABLE_RETAIL_VT_CTCDRIVERBASE
CTCDriverBase(CThing&);
#endif

#endif
#ifdef FABLE_RETAIL_CTCDRIVERBASE_ISDRIVERTYPE
    // Retail opt-in (chunk 864, row 0x0050A650 via the CThingSearchTools TCD rough-area body): the one virtual every driver adds
    // after CTCBase's 28 slots (slot 28, +0x70). PDB name: `?IsDriverType@CTCD<X>@@UBE_NJ@Z` for every driver in
    // ghidra_out/egor_pdb_names.tsv (CTCDRegionExit 0x00737480, CTCDNavigationSeed 0x004F1D73; J = long), so `bool (long) const`.
    // Each driver compares the argument with its own driver type (retail CTCDRegionExit 0x00779940 `cmp ecx,19h ; sete al`,
    // CTCDNavigationSeed 0x004D4222 `cmp [esp+4],15h ; sete al`); the rough-area TCD scans call it (0x00518900 `push 19h ; call [edx+70h]`).
public:
#ifndef FABLE_RETAIL_VT_CTCDRIVERBASE
    virtual bool IsDriverType(long type) const;                          // slot 28 (+0x70)
#endif
#endif
#ifdef FABLE_RETAIL_CTCDRIVERBASE_VSLOTS
    // agentFAM03 (2026-11-11): retail virtuals missing from this declaration, declaration only (no layout change).
    // Slots: the TLC vtable aligned with the Xbox 360 Test PDB order on TLC-named slots; spellings: Ego_r / FableWin name sets.
public:
#ifndef FABLE_RETAIL_VT_CTCDRIVERBASE
    virtual bool IsDriver() const;  // slot 24, 0x004D3F28
#endif
public:
#ifndef FABLE_RETAIL_VT_CTCDRIVERBASE
    virtual void CreateAdditionalTCs();  // slot 29, 0x004D3F2B
#endif
public:
#endif
};
FABLE_STATIC_ASSERT_AT(55, sizeof(CTCDriverBase)==0xc);
#endif
#endif
