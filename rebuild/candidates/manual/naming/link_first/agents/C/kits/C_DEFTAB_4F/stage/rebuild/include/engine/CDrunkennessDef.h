#ifndef FABLE_ENGINE_CDRUNKENNESSDEF_RETAIL_H
#define FABLE_ENGINE_CDRUNKENNESSDEF_RETAIL_H
// New header (PLAN3 N2 S2_SPLIT26H, 2026-12-15; the wfh4 WH4B-DEFS form of engine/CCarryingDef.h). Only the generated pad model
// engine/_quarantine/CDrunkennessDef.h existed (guard FABLE_ENGINE_CDRUNKENNESSDEF_H, not reused; base flattened into pads; its one
// conflict is CDrunkennessDef::Copy 0x004E0F1B moving the +0x28 float as a dword). RTTI .?AVCDrunkennessDef@@ : CSubDefClassBase : CDefClassBase :
// CDefPointeeBase : CResource (ghidra_out/rtti_bases.tsv), vtable 0x0123CB3C. Members: Ego_r.pdb names / order (struct_layouts_egor.tsv,
// sizeof 44) at the retail offsets (packed 0x25-byte def base): DrunkennessThresholdMult +0x28 (row 0x007BB800 reads [def+28h]), sizeof 0x2C.
// No destructor or virtual override is declared (declarations only where a row needs one). Needs FABLE_RETAIL_DEF_CLASS_BASE.
#include <stddef.h>
#include "rebuild_abi.h"
#include "engine/CSubDefClassBase.h"
class CDrunkennessDef : public CSubDefClassBase {
public:
    float DrunkennessThresholdMult;                                     // +0x28
#ifdef FABLE_RETAIL_CDRUNKENNESSDEF_TYPENAME_INLINE
// Opt-in (PLAN3 N2 S2_SPLIT26H): FableWin.pdb ?StatGetTypeName@CDrunkennessDef@@SI?AVCCharString@@XZ (public static fastcall; its 47-byte body is
// emitted in the user object debug\tc_drunkenness.obj, no Ego_r.pdb or Fable.exe copy: inline). Declaration here, the inline body at the end.
public: static CCharString FABLE_FASTCALL StatGetTypeName();
#endif
#ifdef FABLE_RETAIL_CDRUNKENNESSDEF_DEF_OVERRIDES
// Opt-in (rows 0x004D8C91 and 0x004E0F1B): the class's own functions in the class table 0x0123CB3C of Fable.exe and the static allocator, as the class records of both PDBs
// declare them. Declarations only.
public:
    static CDefClassBase* FABLE_FASTCALL Alloc();             // 0x004D8C91
    virtual void Transfer(class CPersistContext&);                 // slot 18 0x004DC96F
    virtual void Copy(const CDefClassBase*);                  // slot 19 0x004E0F1B
    virtual unsigned long GetSizeofClass();                   // slot 20 0x004D52FA
#endif
};
FABLE_STATIC_ASSERT_AT(23, offsetof(CDrunkennessDef, DrunkennessThresholdMult) == 0x28);
FABLE_STATIC_ASSERT_AT(24, sizeof(CDrunkennessDef) == 0x2c);
#ifdef FABLE_RETAIL_CDRUNKENNESSDEF_TYPENAME_INLINE
// The inline body (S2_SIZE2's out-of-class form), so a TU that instantiates GetSubDef<CDrunkennessDef> builds the "CDrunkennessDef" literal in place
// as the home 0x007BB920 does. Needs fable_string.h (CCharString complete).
inline CCharString FABLE_FASTCALL CDrunkennessDef::StatGetTypeName(){return CCharString("CDrunkennessDef",-1);}
#endif
#endif // FABLE_ENGINE_CDRUNKENNESSDEF_RETAIL_H
