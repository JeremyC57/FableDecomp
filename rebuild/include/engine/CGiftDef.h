#ifndef FABLE_ENGINE_CGIFTDEF_SHARED_H
#define FABLE_ENGINE_CGIFTDEF_SHARED_H
// CGiftDef (NEW shared header, agentNF10, rows 0x00894BF0 / 0x00894C90 / 0x00894D30 CGameScriptInterface::IsGiftRomantic / Friendly /
// Offensive): RTTI .?AVCGiftDef@@ : CSubDefClassBase : CDefClassBase (ghidra_out/rtti_bases.tsv). Members: Ego_r.pdb CGiftDef
// (struct_layouts_egor.tsv, 0x30, no container: the same offsets in retail) Type (EGiftType) +0x28, IsWeddingRing +0x2C; retail reads
// Type `mov edx,[ecx+28h]` off GetSubDef<CGiftDef> 0x006D3EF0 (0x00894C3C). StatGetTypeName: FableWin.pdb
// ?StatGetTypeName@CGiftDef@@SI?AVCCharString@@XZ (inline in Ego_r.pdb and retail), the class-name literal. EGiftType's enumerators
// are in no name set on disk (the rows compare with 0 / 1 / 2), so the enum is declared without them. The generated flat model stays in
// engine/_quarantine/CGiftDef.h (a different include guard). Needs FABLE_RETAIL_DEF_CLASS_BASE and fable_string.h.
#include <stddef.h>
#include "rebuild_abi.h"
#include "engine/CSubDefClassBase.h"
#ifdef _MSC_VER
enum EGiftType;                                                          // MS forward enum (enumerators unproven)
#else
enum EGiftType { };
#endif
class CGiftDef : public CSubDefClassBase {
public:
    static CCharString __fastcall StatGetTypeName() { return CCharString("CGiftDef", -1); }
    unsigned char _pad_0x25[0x3];                                        // +0x25
    EGiftType Type;                                                      // +0x28
    bool IsWeddingRing;                                                  // +0x2c
#ifdef FABLE_RETAIL_CGIFTDEF_RTTI_DECLS
    // Opt-in (NF324, 2026-11-24): declarations only, no layout change. Each member below is the one the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names at its address, in the PDB spelling (access, const, types); each overrides a virtual
    // its base chain declares (clang override probe, made-up-name control fails): no new slot.
    // 0x004D41AB: ?GetSizeofClass@CGiftDef@@UAEKXZ (FableWin.pdb)
public:
    virtual unsigned long GetSizeofClass();
#endif
#ifdef FABLE_RETAIL_CGIFTDEF_ALLOC
// Opt-in (agent DEF5, 2026-12-06, row 0x004D8547 CGiftDef::Alloc): the static allocator ?Alloc@CGiftDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb).
// Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
#ifdef FABLE_RETAIL_CGIFTDEF_DEF_VIRTUALS
    // Opt-in (agent DEF5, 2026-12-06, row 0x004D8547 CGiftDef::Alloc): declarations only, no layout change. R1 (owner 2026-12-06): no ctor is
    // declared: Ego_r.pdb and FableWin.pdb type records mark CGiftDef's default ctor compiler-generated, so the class keeps the implicit one.
    // CDefClassBase pure-virtual overrides that both PDBs' CGiftDef type records declare, at the addresses the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names:
    //   ?Transfer@CGiftDef@@UAEXAAVCPersistContext@@@Z 0x004DE545 (Ego_r.pdb + FableWin.pdb)
    //   ?Copy@CGiftDef@@UAEXPBVCDefClassBase@@@Z 0x004E077D (FableWin.pdb name set only: one PDB)
public:
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
#endif
};
FABLE_STATIC_ASSERT_AT(25, sizeof(CGiftDef) == 0x30);
FABLE_STATIC_ASSERT_AT(26, offsetof(CGiftDef, Type) == 0x28);
#endif
