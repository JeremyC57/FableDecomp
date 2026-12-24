#ifndef FABLE_ENGINE_CSPECIALABILITIESMULTISTRIKEDEF_H
#define FABLE_ENGINE_CSPECIALABILITIESMULTISTRIKEDEF_H
// New shared header (chunk 1024, row 0x007CD390 CTCMultiStrike::CTCMultiStrike): the retail CSpecialAbilitiesMultiStrikeDef, laid out
// as the sibling CSpecialAbilities*Def headers (CParentDefClassBase base, the first member at +0x3C): the 10 Ego_r.pdb members in order
// and spelling (ghidra_out/struct_layouts_egor.tsv, 180 bytes there, Sounds +0x40) with 12-byte STLport vectors (retail 0x9C). The ctor
// reads Sounds +0x3C (`mov edx,[ecx+eax*4+3Ch]`, 0x007CD620); the landed StartMultiHit 0x007CCB00 reads DelayTimeSecs at +0x6C.
// Needs FABLE_RETAIL_CDEFSTRINGTABLE and FABLE_RETAIL_CCHARSTRING (engine/CDefString.h).
#ifndef FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#endif
#include "engine/CParentDefClassBase.h"
#include "engine/CDefString.h"
#include "stlport/fable_containers.h"
class CSpecialAbilitiesMultiStrikeDef : public CParentDefClassBase {
public:
    CDefString Sounds[4];                                                        // +0x3C
    CDefString Animations[4];                                                    // +0x4C
    float HighlightWidth;                                                        // +0x5C
    std::vector<long,std::allocator<long> > HighlightColor;                      // +0x60
    std::vector<float,std::allocator<float> > DelayTimeSecs;                     // +0x6C
    std::vector<long,std::allocator<long> > NumHits;                             // +0x78
    std::vector<float,std::allocator<float> > PerHitDamagerMultiplier;           // +0x84
    std::vector<CCharString,std::allocator<CCharString> > AttachmentPoint;       // +0x90
#ifdef FABLE_RETAIL_CSPECIALABILITIESMULTISTRIKEDEF_ALLOC
// Opt-in (wfE11, 2026-11-15, row 0x0044C72B CGameDefinitionManager::InitAndCompile, which registers its address): the static allocator
// ?Alloc@CSpecialAbilitiesMultiStrikeDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb). Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
#ifdef FABLE_RETAIL_CSPECIALABILITIESMULTISTRIKEDEF_COPY_DECLS
    // Opt-in (NF337, 2026-11-24): declarations only, no layout change, for CSpecialAbilitiesMultiStrikeDef::Copy 0x0045F711, which tail-calls the out-of-line
    // operator= (retail `jmp` 0x0045F716). ?Copy@CSpecialAbilitiesMultiStrikeDef@@UAEXPBVCDefClassBase@@@Z is the member the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names at 0x0045F711 (slot 19; it overrides CDefClassBase::Copy: clang override probe, made-up-name
    // control fails); ??4CSpecialAbilitiesMultiStrikeDef@@QAEAAV0@ABV0@@Z (Ego_r.pdb + FableWin.pdb) is the operator= at 0x0045F716.
public:
    virtual void Copy(const CDefClassBase*);
    CSpecialAbilitiesMultiStrikeDef& operator=(const CSpecialAbilitiesMultiStrikeDef&);
#endif
#ifdef FABLE_RETAIL_CSPECIALABILITIESMULTISTRIKEDEF_DTOR_DECL
    // Opt-in (row 0x00457178): the destructor ??1CSpecialAbilitiesMultiStrikeDef@@UAE@XZ 0x0045720A (Ego_r.pdb 0x0045FD1E, FableWin.pdb 0x01940BEC) stays a call in the deleting destructor, slot 0, as in Fable.exe.
    // Declaration only; slot 0 is the base's.
public:
    virtual ~CSpecialAbilitiesMultiStrikeDef();
#endif
#ifdef FABLE_RETAIL_CSPECIALABILITIESMULTISTRIKEDEF_DEF_OVERRIDES
    // Opt-in (row 0x00457178): the default constructor and the overrides of slots 18 and 20 of the class table 0x0123412C, as both PDBs' class records
    // declare them (0x00457178, 0x00472415, 0x004571E8). Declarations only.
public:
    CSpecialAbilitiesMultiStrikeDef();
    virtual void Transfer(CPersistContext&);
    virtual unsigned long GetSizeofClass();
#endif
};
#endif
