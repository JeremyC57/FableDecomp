#ifndef FABLE_ENGINE_CFRONTENDDEF_H
#define FABLE_ENGINE_CFRONTENDDEF_H
// Chunk 2051 (row 0x0042EC7C CNewFrontendGameComponent::Run). RTTI .?AVCFrontEndDef@@ : CParentDefClassBase (packed 0x39);
// Ego_r.pdb members vAttractModeMovie (vector<CCharString>, retail STLport 0xC at +0x3C: Run 0x0042F115 reads _M_start +0x3C /
// _M_finish +0x40), ErrorMessageBackgroundGraphic +0x48, ButtonABigGraphic +0x4C, ButtonBBigGraphic +0x50; sizeof 0x54.
#ifndef FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#endif
#include "engine/CParentDefClassBase.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
class CFrontEndDef : public CParentDefClassBase {
public:
#ifdef FABLE_RETAIL_CFRONTENDDEF_TRANSFER
// Opt-in (NF40, 2026-11-16, row 0x004331C0 CFrontEndDef::Transfer): Ego_r.pdb / FableWin.pdb ?Transfer@CFrontEndDef@@UAEXAAVCPersistContext@@@Z, the def's
// override of CDefClassBase::Transfer (virtual slot 18). Declaration only (the elaborated class needs no include); no layout change.
public: virtual void Transfer(class CPersistContext&);
public:
#endif
#ifdef FABLE_RETAIL_CFRONTENDDEF_HP28_DECLS
// HP28 opt-in (2026-11-30, NF520 SLOT_QUEUE header_lane, row 0x00431E30): FableWin.pdb ?GetSizeofClass@CFrontEndDef@@UAEKXZ (one PDB), the def's
// override of CDefClassBase::GetSizeofClass (virtual slot 20; retail ??_7CFrontEndDef@@6B@ 0x01230FBC slot 20 = 0x00431E30,
// rtti-vtables-full.tsv). Declaration only; no layout change.
public: virtual unsigned long GetSizeofClass();                              // 0x00431E30 (slot 20)
public:
#endif
#ifdef FABLE_RETAIL_CFRONTENDDEF_ALLOC
// Opt-in (DEF6, 2026-12-06, row 0x00433080 CFrontEndDef::Alloc; use with _TRANSFER and _HP28_DECLS): Ego_r.pdb + FableWin.pdb
// ?Alloc@CFrontEndDef@@SIPAVCDefClassBase@@XZ and ?Copy@CFrontEndDef@@UAEXPBVCDefClassBase@@@Z (retail vftable 0x01230FBC slot 19 = 0x00432E50);
// both PDBs' type records mark ~CFrontEndDef user-declared (public virtual), the default ctor compiler-generated (R1: not declared). The
// destructor is inline: retail ??_G 0x00431E40 (slot 0) expands it (vector<CCharString> dtor 0x00414EA0, then ~CParentDefClassBase 0x00430300),
// as the landed ??_G row models it. Declarations only; no layout change.
public: static CDefClassBase* FABLE_FASTCALL Alloc();
public: virtual void Copy(const CDefClassBase*);
public: virtual ~CFrontEndDef() { }
public:
#endif
#ifdef FABLE_RETAIL_CFRONTENDDEF_CTOR_DECL
// Opt-in (agent DEF12, 2026-12-06, row 0x00431DF0, the PDB-proven ??0CFrontEndDef@@QAE@XZ): declaration only, no layout change. Both PDBs mark
// the default ctor compiler-generated (R1); 0x00431DF0 is that implicit ctor's out-of-line COMDAT, defined here through this declaration, which the
// HEAD row-local class already had (the landed Alloc 0x00433080's object emits the identical implicit COMDAT: an Option S thin row is the R1 form; DEF12 RULINGS 4). Use with _TRANSFER, _HP28_DECLS and _ALLOC (the complete retail vftable 0x01230FBC).
public: CFrontEndDef();
public:
#endif
    std::vector<CCharString> vAttractModeMovie;                               // +0x3C
    long ErrorMessageBackgroundGraphic;                                       // +0x48
    long ButtonABigGraphic;                                                   // +0x4C
    long ButtonBBigGraphic;                                                   // +0x50
};
#endif
