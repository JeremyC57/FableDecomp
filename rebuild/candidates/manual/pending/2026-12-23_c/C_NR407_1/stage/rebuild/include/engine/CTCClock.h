#ifndef FABLE_ENGINE_CTCCLOCK_H
#define FABLE_ENGINE_CTCCLOCK_H
// NEW (agentNF11, row 0x00732850 CTCClock::OnInitialActivate): the clock component. RTTI .?AVCTCClock@@ : CTCBase
// (ghidra_out/rtti_bases.tsv). Members: Ego_r.pdb CTCClock (struct_layouts_egor.tsv, 0x14, no STL member: the same offsets in
// retail; OnInitialActivate stores LastTimeUpdated `mov dword ptr [ebx+10h],3F000000h` at 0x00732859). Methods: the Ego_r.pdb /
// FableWin.pdb spelling the row defines (?OnInitialActivate@CTCClock@@UAEXXZ: public virtual, CTCBase slot 6). Needs
// FABLE_RETAIL_CTCBASE and FABLE_RETAIL_DEF_CLASS_BASE.
#include <stddef.h>
#include "rebuild_abi.h"
#include "engine/CTCBase.h"
#include "engine/CDefPointer.h"
class CClockDef;
class CTCClock : public CTCBase {
public:
#ifdef FABLE_RETAIL_VT_CTCCLOCK
    // Opt-in (row 0x00732780): the constructor and every virtual function of the class records of Ego_r.pdb and FableWin.pdb; class table 0x01267044. Declarations only.
    CTCClock(CThing&);                                                   // 0x00732780
    virtual void OnCreate();                                             //  4 0x007327F0
    virtual void Copy(const CTCBase&);                                   // 12 0x007327B0
    virtual void FrameUpdate();                                          //  9 0x00732950
    virtual bool HasFrameUpdate() const;                                 //  8 0x00732BC0
    virtual ETCInterfaceType GetInterfaceType() const;                   // 21 0x00732B90
    virtual CCharString GetClassTypeName() const;                        // 22 0x00732BA0
    // Both PDBs mark the destructor as the compiler's.
#endif
#ifdef FABLE_RETAIL_CTCCLOCK_ALLOC_DECL
    // Opt-in (row 0x004D3422, which defines it): Ego_r.pdb + FableWin.pdb ?Alloc@CTCClock@@SIPAVCTCBase@@AAVCThing@@@Z. Declaration only.
    static CTCBase* FABLE_FASTCALL Alloc(CThing& thing);                  // 0x004D3422
#endif
    virtual void OnInitialActivate();                                    // slot 6 0x00732850
private:
    CDefPointer<const CClockDef> PDef;                                   // +0x0c
    float                        LastTimeUpdated;                        // +0x10
#if defined(FABLE_RETAIL_CTCCLOCK_VSLOTS) && !defined(FABLE_RETAIL_VT_CTCCLOCK)
    // agentFAM03 (2026-11-11): retail virtuals missing from this declaration, declaration only (no layout change).
    // Slots: the TLC vtable aligned with the Xbox 360 Test PDB order on TLC-named slots; spellings: Ego_r / FableWin name sets.
public:
    virtual bool HasFrameUpdate() const;  // slot 8, 0x00732BC0
public:
#endif
};
FABLE_STATIC_ASSERT_AT(27, sizeof(CTCClock) == 0x14);
#endif
