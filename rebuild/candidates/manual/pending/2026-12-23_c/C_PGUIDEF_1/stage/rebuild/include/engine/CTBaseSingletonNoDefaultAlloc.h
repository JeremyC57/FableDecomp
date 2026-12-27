#ifndef FABLE_ENGINE_CTBASESINGLETONNODEFAULTALLOC_H
#define FABLE_ENGINE_CTBASESINGLETONNODEFAULTALLOC_H
#include "engine/CCountedPointer.h"
// Original PDB template: independent polymorphic class, size4; PClass private static.
template<class T> class CTBaseSingletonNoDefaultAlloc {
private: static CCountedPointer<T> PClass;
#ifdef FABLE_RETAIL_SINGLETON_PROTECTED_CTOR
    // Opt-in (row 0x0043B570): the default constructor is written and protected (class records of Ego_r.pdb and FableWin.pdb). FableWin.pdb and
    // Ego_d.pdb have the name ??0?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@IAE@XZ, and the same for CDriveManager and CQuestManager;
    // Ego_r.pdb has no such name. Without this switch the compiler makes a public one.
protected: CTBaseSingletonNoDefaultAlloc() { }
#endif
public:
#ifdef FABLE_RETAIL_SINGLETON_INLINE_DTOR
    // HP28 opt-in (2026-11-30, R522-3; for row 0x0043CB60's `new CTBaseSingletonNoDefaultAlloc<CPlayerGui>`): the template's virtual
    // destructor inline and empty, so the includer emits the template's own ??_G (Ego_r.pdb
    // ??_G?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@UAEPAXI@Z, one PDB) and ??_7 with no ??1 call (the retail body has none).
    // Same vptr; no layout change. The default branch below is unchanged.
    virtual ~CTBaseSingletonNoDefaultAlloc() { }
#else
    virtual ~CTBaseSingletonNoDefaultAlloc();
#endif
    static T& __fastcall Get() { return *PClass; }
#ifdef FABLE_RETAIL_SINGLETON_ISSETUP
    // Retail opt-in (chunk 890, row 0x00498490 CProgressDisplay::DrawRetailDisplay): FableWin.pdb
    // ?IsSingletonSetup@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@SI_NXZ (0x018B5D80, public static __fastcall; inline in retail:
    // DrawRetailDisplay tests the PClass object word in place, `mov eax,[013B8790h] ; test eax,eax ; je`, 0x004985F8 / 0x00499167).
    static bool __fastcall IsSingletonSetup() { return !PClass.IsNull(); }
#endif
#ifdef FABLE_RETAIL_SINGLETON_SET
    // Retail opt-in (agentNF7, row 0x004A6550 CWorld::PostInit): FableWin.pdb
    // ?Set@?$CTBaseSingletonNoDefaultAlloc@VCQuestManager@@@@SIXPAVCQuestManager@@@Z (also the CPlayerGui / CDriveManager instances;
    // public static __fastcall, no out-of-line copy in retail): PostInit resets the PClass slot itself (`push <new CQuestManager> ;
    // mov ecx,offset 0x013B89FC ; call 0x004A9A10` = CCountedPointer<CQuestManager>::Reset). Body = that Reset.
    static void __fastcall Set(T* item) { PClass.Reset(item); }
#endif
};

#endif
