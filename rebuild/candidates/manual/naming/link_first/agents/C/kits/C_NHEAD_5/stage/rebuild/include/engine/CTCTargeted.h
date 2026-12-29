// Retail opt-in (Codex pass21): FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST exposes original targeting helpers; row00804020 retains both-PDB/donor/native proof.
#ifndef FABLE_ENGINE_CTCTARGETED_H
#define FABLE_ENGINE_CTCTARGETED_H
#ifdef FABLE_RETAIL_CTCTARGETED
// Retail branch (chunk 732, CThingPlayerCreature melee rows): the polymorphic CTCTargeted over FABLE_RETAIL_CTCBASE (RTTI
// .?AVCTCTargeted@@ : CTCBase@0), Ego_r.pdb members (no container: the offsets hold in retail). FableWin.pdb inline accessors
// ?GetTargetingFlags@CTCTargeted@@QBEKXZ and ?IsZTargetable@CTCTargeted@@QBE_NXZ; retail tests TargetingFlags bit 2 in place
// (`test byte ptr [eax+0Ch],4`, 0x006AA982 / 0x006AAEDB) to accept a melee target. The flag value (ETargetingType 4) is read from
// those bytes; its enumerator name is not on disk. StatGetInterfaceType: TCI_TARGETED (9).
#ifndef FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE
#endif
#include "engine/CTCBase.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CDefPointer.h"
class CTargetingDef;
enum ETargetingType;                                                     // MS forward enum (the row defines the enumerators it uses)
class CTCTargeted : public CTCBase {
#ifdef FABLE_RETAIL_CTCTARGETED_PASS22_TARGETABLE
public:
    // Both original PDBs and native007EA280.
    bool IsTargetable()const;
#endif

public:
    static ETCInterfaceType __fastcall StatGetInterfaceType() { return TCI_TARGETED; }
#ifdef FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST
    long GetNumTargetPoints()const;
    C3DVector GetTargetPoint(long,float)const;
    bool IsValidTargetWithoutLOS()const{return ValidTargetWithoutLOS;}
#endif
#ifdef FABLE_RETAIL_CTCTARGETED_GETALLTARGETPOINTS
    // agentC37 (row 0x007EA580): Ego_r.pdb / FableWin.pdb ?GetAllTargetPoints@CTCTargeted@@QBEXAAV?$vector@U?$pair@VC3DVector@@J@std@@V?$allocator@U?$pair@VC3DVector@@J@std@@@2@@std@@M@Z.
    // Declarations only (needs stlport/fable_containers.h and engine/C3DVector.h). The two getters it uses are declared here as well when
    // FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST (which also selects another C3DVector copy-constructor text) is not defined.
    void GetAllTargetPoints(std::vector<std::pair<C3DVector, long> >& points, float scale) const;   // 0x007EA580
#ifndef FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST
    long GetNumTargetPoints() const;                                     // 0x007EA2D0
    C3DVector GetTargetPoint(long index, float scale) const;             // 0x007EA490
#endif
#endif
    unsigned long GetTargetingFlags() const { return TargetingFlags; }
#ifdef FABLE_RETAIL_CTCTARGETED_RETURNTODEFAULTTARGETINGFLAGS
    // Opt-in (row 0x007EA2B0), off by default: Ego_r.pdb + FableWin.pdb ?ReturnToDefaultTargetingFlags@CTCTargeted@@QAEXXZ. Declaration only.
    void ReturnToDefaultTargetingFlags();                                // 0x007EA2B0
#endif
#ifdef FABLE_RETAIL_CTCTARGETED_ISZTARGETABLE_DECL
    // e06 egod opt-in (row 0x00805600 CTCTargetingPlayer::FrameUpdate, another TU): Ego_r.pdb ?IsZTargetable@CTCTargeted@@QBE_NXZ is an
    // out-of-line member (Ego_r donor 0x007E44D0 = retail 0x007EA290, between IsTargetable and ReturnToDefaultTargetingFlags); callers
    // outside tc_targeted.obj call it (0x008056F0, 0x006A84F0's landed row). Declaration only.
    bool IsZTargetable() const;                                          // 0x007EA290
#else
    bool IsZTargetable() const { if (TargetingFlags & 4) return true; return false; }   // two-return form: only it folds to `test byte ptr [eax+0Ch],4` under VC7.1 (the `!= 0` / `?:` forms emit shr/test)
#endif
    // Chunk 755 (row 0x00729F60 CTCActionUseScriptedHook::OnInitialActivate): FableWin.pdb ?SetTargetable@CTCTargeted@@QAEX_N@Z (inline in
    // retail: `mov byte ptr [ecx+10h],1` at 0x00729FDD) and ?AddTargetingFlag@CTCTargeted@@QAEXW4ETargetingType@@@Z (out of line, 0x007EA240).
    void SetTargetable(bool targetable) { Targetable = targetable; }
    void AddTargetingFlag(ETargetingType flag);                          // 0x007EA240
#ifdef FABLE_RETAIL_CTCTARGETED_GLOW
    // Retail opt-in (chunk 867, row 0x0064BFBA NPlayerGui::CDrawHighlightingTargetingCursor::Draw): FableWin.pdb
    // ?IsToUseTargetGlow@CTCTargeted@@QBE_NXZ, inline in retail (`cmp byte [eax+11h],0`: a target that declines the glow is not
    // highlighted). No layout change.
    bool IsToUseTargetGlow() const { return UseTargetGlow; }
#endif
#ifdef FABLE_RETAIL_CTCTARGETED_PTARGETINGDEF
    // Retail opt-in (chunk 1025, row 0x00802B60 GetTargetingRangeForTarget): FableWin.pdb
    // ?GetPTargetingDef@CTCTargeted@@QBE?AV?$CDefPointer@$$CBVCTargetingDef@@@@XZ (by value; inline in retail: the caller reads
    // PTargetingDef +0x14 in place and add-refs it, 0x00802BA2). No layout change.
    CDefPointer<const CTargetingDef> GetPTargetingDef() const { return PTargetingDef; }
#endif
private:
    unsigned long TargetingFlags;                            // +0x0c
    bool Targetable;                                         // +0x10
    bool UseTargetGlow;                                      // +0x11
    bool ValidTargetWithoutLOS;                              // +0x12
    CDefPointer<const CTargetingDef> PTargetingDef;          // +0x14
#ifdef FABLE_RETAIL_CTCTARGETED_VSLOTS
    // agentFAM03 (2026-11-11): retail virtuals the declarations above lack, declaration only (no layout change; the
    // vtable already exists). Slots from the TLC vtable aligned with the Xbox 360 Test PDB order on TLC-named slots;
    // spellings from the Ego_r / FableWin name sets.
public:
    virtual bool IsComponentSerialisable() const;  // slot 23, 0x004DA936
public:
#endif
#ifdef FABLE_RETAIL_CTCTARGETED_VSLOTS3
// agentFAM05 (2026-11-11): retail virtual override this declaration lacks, declaration only (no layout change; the vtable exists). Slot from the TLC
// vtable (agentFAM03 proof, re-verified by agentFAM05); spelling from the Ego_r / FableWin name sets
// (?OnSerialise@CTCTargeted@@MAEXAAVCPersistContext@@_N@Z: protected).
protected:
    virtual void OnSerialise(CPersistContext&, bool);  // slot 1, 0x007EA550
public:
#endif // FABLE_RETAIL_CTCTARGETED_VSLOTS3
};
FABLE_STATIC_ASSERT_AT(67, sizeof(CTCTargeted) == 0x18);
#else
// GENERATED by tools/decomp_pipeline/gen_class_headers.py -- do not edit by hand.
// Donor: Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) sizeof CTCTargeted = 0x18.
// Retail evidence: 1 trusted landed function(s); reconciliation clean.
// Members are original Lionhead names; `_pad_*` are unnamed bytes; opaque
// `unsigned char X[N]` members carry their real (composite/template) type in a comment.
#include <stddef.h>
#include "rebuild_abi.h"

class CDefPointeeBase;

#pragma pack(push, 1)
class CTCTargeted {
public:
    void*            __vftable;                              // +0x00 vptr, or first dword of a flattened base subobject
    long             obj;                                    // +0x04 retail-only long (previous header)
    unsigned char    _pad_0x08[0x4];                         // +0x08
    unsigned long    TargetingFlags;                         // +0x0c
    bool             Targetable;                             // +0x10
    bool             UseTargetGlow;                          // +0x11
    bool             ValidTargetWithoutLOS;                  // +0x12
    unsigned char    _pad_0x13[0x1];                         // +0x13
    CDefPointeeBase* PTargetingDef_Object;                   // +0x14 CDefPointer<CTargetingDef_const_>::Object
#ifdef FABLE_RETAIL_CTCTARGETED_FLAT_RETURNTODEFAULTTARGETINGFLAGS
    // Opt-in (row 0x007EA2B0, which defines it): Ego_r.pdb / FableWin.pdb ?ReturnToDefaultTargetingFlags@CTCTargeted@@QAEXXZ. Declaration only: no layout change.
    void ReturnToDefaultTargetingFlags();                    // 0x007EA2B0
#endif
};
#pragma pack(pop)

FABLE_STATIC_ASSERT_AT(94, sizeof(CTCTargeted) == 0x18);
FABLE_STATIC_ASSERT_AT(95, offsetof(CTCTargeted, __vftable) == 0x0);
FABLE_STATIC_ASSERT_AT(96, offsetof(CTCTargeted, obj) == 0x4);
FABLE_STATIC_ASSERT_AT(97, offsetof(CTCTargeted, TargetingFlags) == 0xc);
FABLE_STATIC_ASSERT_AT(98, offsetof(CTCTargeted, Targetable) == 0x10);
FABLE_STATIC_ASSERT_AT(99, offsetof(CTCTargeted, UseTargetGlow) == 0x11);
FABLE_STATIC_ASSERT_AT(100, offsetof(CTCTargeted, ValidTargetWithoutLOS) == 0x12);
FABLE_STATIC_ASSERT_AT(101, offsetof(CTCTargeted, PTargetingDef_Object) == 0x14);

#endif // FABLE_RETAIL_CTCTARGETED
#endif // FABLE_ENGINE_CTCTARGETED_H
