#ifndef FABLE_ENGINE_CRUMBLEDEF_RETAIL_H
#define FABLE_ENGINE_CRUMBLEDEF_RETAIL_H
// New header (PLAN3 N2 S2_SPLIT26H, 2026-12-15; the wfh4 WH4B-DEFS form of engine/CCarryingDef.h). Only the generated pad model
// engine/_quarantine/CRumbleDef.h existed (guard FABLE_ENGINE_CRUMBLEDEF_H, not reused; base flattened into pads; quarantined for its
// size: Ego_r sizeof 72 against retail GetSizeofClass 64, the STLport maps being 12 bytes in retail and 16 in Ego_r). RTTI
// .?AVCRumbleDef@@ : CSubDefClassBase : CDefClassBase : CDefPointeeBase : CResource (ghidra_out/rtti_bases.tsv), vtable 0x0124273C. Members:
// Ego_r.pdb names / order (struct_layouts_egor.tsv) at the retail offsets (packed 0x25-byte def base, 12-byte STLport maps; the landed
// 0x007F1B70 reads the maps at +0x28 / +0x34): sizeof 0x40. The maps are opaque (their real types in the comments), so includers need no
// STLport map or quake enums. Ego_r declares the destructor (??1CRumbleDef@@UAE@XZ); not declared here (declarations only where a row
// needs one). Needs FABLE_RETAIL_DEF_CLASS_BASE.
#include <stddef.h>
#include "rebuild_abi.h"
#include "engine/CSubDefClassBase.h"
class CRumbleDef : public CSubDefClassBase {
public:
    unsigned char _pad_0x25[0x3];                                       // +0x25 (the alignment gap after the packed def base)
#ifdef FABLE_RETAIL_CRUMBLEDEF_MAPS
    // Opt-in (row 0x007F1B70): the two maps with their Ego_r.pdb types; needs EQuakeStrength / EQuakeLength complete and stlport/fable_map.h. Same layout.
    std::map<EQuakeStrength, float> QuakeIntensities;                    // +0x28
    std::map<EQuakeLength, float>   QuakeDurations;                      // +0x34
#else
    unsigned char QuakeIntensities[0xc];                                // +0x28 std::map<EQuakeStrength, float>
    unsigned char QuakeDurations[0xc];                                  // +0x34 std::map<EQuakeLength, float>
#endif
#ifdef FABLE_RETAIL_CRUMBLEDEF_VIRTUALS
    // Opt-in (row 0x004E1722): the methods of Ego_r.pdb and FableWin.pdb; the three virtual ones fill slots 18 to 20 of the class table 0x0124273C. In both
    // PDBs the constructors, the destructor and operator= are the compiler's own, so none is declared.
    virtual void Copy(const CDefClassBase*);                             // 0x004E64EE
    virtual unsigned long GetSizeofClass();                              // 0x004E1744
    static CDefClassBase* FABLE_FASTCALL Alloc();                        // 0x004E3290
    virtual void Transfer(CPersistContext&);                             // 0x004E676A
#endif
#ifdef FABLE_RETAIL_CRUMBLEDEF_TYPENAME_INLINE
// Opt-in (PLAN3 N2 S2_SPLIT26H): FableWin.pdb ?StatGetTypeName@CRumbleDef@@SI?AVCCharString@@XZ (public static fastcall; its 47-byte body is
// emitted in the user object debug\tcd_rumble.obj, no Ego_r.pdb or Fable.exe copy: inline). Declaration here, the inline body at the end.
public: static CCharString FABLE_FASTCALL StatGetTypeName();
#endif
};
FABLE_STATIC_ASSERT_AT(27, offsetof(CRumbleDef, QuakeIntensities) == 0x28);
FABLE_STATIC_ASSERT_AT(28, offsetof(CRumbleDef, QuakeDurations) == 0x34);
FABLE_STATIC_ASSERT_AT(29, sizeof(CRumbleDef) == 0x40);
#ifdef FABLE_RETAIL_CRUMBLEDEF_TYPENAME_INLINE
// The inline body (S2_SIZE2's out-of-class form), so a TU that instantiates GetSubDef<CRumbleDef> builds the "CRumbleDef" literal in place as
// the home 0x007F1EE0 does. Needs fable_string.h (CCharString complete).
inline CCharString FABLE_FASTCALL CRumbleDef::StatGetTypeName(){return CCharString("CRumbleDef",-1);}
#endif
#endif // FABLE_ENGINE_CRUMBLEDEF_RETAIL_H
