#ifndef FABLE_ENGINE_CBUYABLEHOUSEDEF_RETAIL_H
#define FABLE_ENGINE_CBUYABLEHOUSEDEF_RETAIL_H
// New header (egod e10, row 0x006C14D0 CTCBuyableHouse::OnInitialActivate). Only the generated pad model
// engine/_quarantine/CBuyableHouseDef.h existed. RTTI .?AVCBuyableHouseDef@@ : CSubDefClassBase (Fable.exe; landed 0x006C1B00 /
// 0x006C1250 model it so). Members: Ego_d.pdb class record 0x2F237 (field list 0x2F236: Copy, GetSizeofClass, Alloc, StatGetTypeName,
// IsBuyable, InitiallyEmpty, Price, Rent, DaysBetweenRentPayments, MaxRentBags, IsScripted, IsBuyableWithoutSignpost, Transfer) = Ego_r.pdb
// struct_layouts_egor.tsv names, at the retail offsets (packed 0x25-byte base; STLport vectors 12 bytes: Price +0x28, Rent +0x34, sizeof
// 0x4C; landed 0x006BF9E0 reads IsScripted +0x48, IsBuyableWithoutSignpost +0x49). The inline
// ?StatGetTypeName@CBuyableHouseDef@@SI?AVCCharString@@XZ (Ego_r.pdb / FableWin.pdb) builds the 'CBuyableHouseDef' literal the landed
// GetSubDef<CBuyableHouseDef> 0x006C1B00 passes to GetPSubDefInfo; with it a row can use the shared GetSubDef body
// (FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY). Needs FABLE_RETAIL_DEF_CLASS_BASE and fable_string.h.
#include <stddef.h>
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CSubDefClassBase.h"
class CBuyableHouseDef : public CSubDefClassBase {
public:
    static CCharString FABLE_FASTCALL StatGetTypeName() { return CCharString("CBuyableHouseDef"); }
    bool IsBuyable;                                                      // +0x25
    bool InitiallyEmpty;                                                 // +0x26
    std::vector<long> Price;                                             // +0x28
    std::vector<long> Rent;                                              // +0x34
    long DaysBetweenRentPayments;                                        // +0x40
    long MaxRentBags;                                                    // +0x44
    bool IsScripted;                                                     // +0x48
    bool IsBuyableWithoutSignpost;                                       // +0x49
#ifdef FABLE_RETAIL_CBUYABLEHOUSEDEF_RTTI_DECLS
    // Opt-in (NF324, 2026-11-24): declarations only, no layout change. Each member below is the one the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names at its address, in the PDB spelling (access, const, types); each overrides a virtual
    // its base chain declares (clang override probe, made-up-name control fails): no new slot.
    // 0x004DDB52: ?GetSizeofClass@CBuyableHouseDef@@UAEKXZ (FableWin.pdb)
public:
    virtual unsigned long GetSizeofClass();
#endif
#ifdef FABLE_RETAIL_CBUYABLEHOUSEDEF_ALLOC
// Opt-in (agent DEF, 2026-12-06, row 0x004E0148 CBuyableHouseDef::Alloc): the static allocator ?Alloc@CBuyableHouseDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb).
// Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
#ifdef FABLE_RETAIL_CBUYABLEHOUSEDEF_DEF_OVERRIDES
    // Opt-in (agent DEF, 2026-12-06, row 0x004E0148 CBuyableHouseDef::Alloc): declarations only, no layout change.
    // ??0CBuyableHouseDef@@QAE@XZ (Ego_r.pdb + FableWin.pdb) is the landed out-of-line default constructor 0x004DDB2C; Alloc reaches it by a tail `jmp` after operator new.
    // R1: compiler-generated in Ego_r + FableWin
    // Ego_r.pdb and FableWin.pdb type records mark this default ctor compiler-generated (implicit in retail's class); it is declared
    // here, per the tailjmp recipe of the 2026-12-06 Alloc brief, so the factory calls the landed copy (ruling requested, agent DEF NOTES).
    // CDefClassBase pure-virtual overrides that both PDBs' CBuyableHouseDef type records declare, at the addresses the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names:
    //   ?Transfer@CBuyableHouseDef@@UAEXAAVCPersistContext@@@Z 0x004E7D97 (Ego_r.pdb + FableWin.pdb)
    //   ?Copy@CBuyableHouseDef@@UAEXPBVCDefClassBase@@@Z 0x004E238C (Ego_r.pdb + FableWin.pdb)
public:
    CBuyableHouseDef();
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
#endif
};
FABLE_STATIC_ASSERT_AT(28, offsetof(CBuyableHouseDef, Price) == 0x28);
FABLE_STATIC_ASSERT_AT(29, offsetof(CBuyableHouseDef, IsScripted) == 0x48);
FABLE_STATIC_ASSERT_AT(30, sizeof(CBuyableHouseDef) == 0x4c);
#endif // FABLE_ENGINE_CBUYABLEHOUSEDEF_RETAIL_H
