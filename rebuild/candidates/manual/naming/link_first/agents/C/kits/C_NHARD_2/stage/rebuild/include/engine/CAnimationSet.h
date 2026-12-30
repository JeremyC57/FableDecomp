#ifndef FABLE_ENGINE_CANIMATIONSET_H
#define FABLE_ENGINE_CANIMATIONSET_H
// CAnimationSet (new shared header, chunk 1006, row 0x005B3E4E CTCInventoryClothing::GlobalUpdate): a def's animation bank (the
// Animation member of CAppearanceDef +0x34). Ego_r.pdb layout (36 bytes): Anims +0x00 (CVectorMap<unsigned long, CAnimationEntry>,
// 0x10 in retail), DefaultFlags +0x10, DefaultTransitionTime +0x14, DefaultDelay +0x18, DefaultGroup +0x1C (CDefString) -- kept opaque
// here. Out of line: ?GetAnim@CAnimationSet@@QBEABVCAnimationEntry@@ABVCCharString@@JABVCAnimFilterBase@@@Z (Ego_r.pdb / FableWin.pdb,
// retail 0x005DC340: the entry with that name and variation index that the filter accepts; returned by reference).
#include "rebuild_abi.h"
class CCharString;
class CAnimationEntry;
class CAnimFilterBase;
#ifdef FABLE_RETAIL_CANIMATIONSET_QUERIES
#include "stlport/fable_containers.h"
#endif
#ifdef FABLE_RETAIL_CANIMATIONSET_ANIMS_ENDS
#include "stlport/fable_containers.h"
#endif
#ifdef FABLE_RETAIL_CANIMATIONSET_ANIMS
// Retail opt-in (chunk 1014, row 0x005DCC00 GetRandomAnim): Anims as the Ego_r.pdb CVectorMap<unsigned long, CAnimationEntry> (0x14-byte
// pairs; retail 0x10 bytes: CArray + compare + dirty). Needs the complete CAnimationEntry (engine/CAnimationEntry.h) first.
#include "engine/CVectorMap.h"
#endif
#ifdef FABLE_RETAIL_CANIMATIONSET_TRANSFERBINARYIN
#include "engine/CDefString.h"
class CMemoryDataInputStream;
#endif
class CAnimationSet {
public:
#ifdef FABLE_RETAIL_CANIMATIONSET_CTOR_DECL
    // Opt-in (row 0x0046A130): the default constructor. Declaration only.
    CAnimationSet();                                         // 0x005DD2E0
#endif
#ifdef FABLE_RETAIL_CANIMATIONSET_ASSIGN_DECL
    // Opt-in (row 0x004EBBF2): Ego_r.pdb / FableWin.pdb ??4CAnimationSet@@QAEAAV0@ABV0@@Z, called out of line. Declaration only.
    CAnimationSet& operator=(const CAnimationSet&);          // 0x00471832
#endif
#ifdef FABLE_RETAIL_CANIMATIONSET_TRANSFERBINARYIN
    // Opt-in (row 0x005DD440): Ego_r.pdb / FableWin.pdb ?TransferBinaryIn@CAnimationSet@@QAEXAAVCMemoryDataInputStream@@@Z. With it
    // DefaultGroup has its Ego_r.pdb type CDefString (same 4 bytes at +0x1C). Declaration only.
    void TransferBinaryIn(CMemoryDataInputStream&);          // 0x005DD440
#endif
#ifdef FABLE_RETAIL_CANIMATIONSET_TRANSFERBINARYOUT
    // Opt-in (row 0x0047367A): Ego_r.pdb / FableWin.pdb ?TransferBinaryOut@CAnimationSet@@QBEXAAVCDataOutputStream@@@Z. Declaration only.
    void TransferBinaryOut(class CDataOutputStream&) const;  // 0x005DC070
#endif
#ifdef FABLE_RETAIL_CANIMATIONSET_REMOVE
    // Opt-in (row 0x005DCF70): all three PDBs ?Remove@CAnimationSet@@QAEXABVCCharString@@@Z. Declaration only.
    void Remove(const CCharString& name);                    // 0x005DCF70
    // All three PDBs ?GetDefaultGroupName@CAnimationSet@@QBE?AVCCharString@@XZ, inline in retail. The form with the local `name` is a reading of the
    // code and not from a PDB: 0x005DCFD9 gets the string of DefaultGroup, 0x005DCFE7 makes a second CCharString from it, 0x005DCFF0 destroys the first.
    // Needs FABLE_RETAIL_CANIMATIONSET_TRANSFERBINARYIN for the CDefString member.
    CCharString GetDefaultGroupName() const { CCharString name = DefaultGroup.GetString(); return name; }
#endif
#ifdef FABLE_RETAIL_CANIMATIONSET_ANIMEXISTS
    bool AnimExists(const CCharString&,const CAnimFilterBase&)const;
#endif
    const CAnimationEntry& GetAnim(const CCharString& name, long index, const CAnimFilterBase& filter) const;   // 0x005DC340
#ifdef FABLE_RETAIL_CANIMATIONSET_GETNOANIMS
    // Retail opt-in (agentNF9, rows 0x006631C0 / 0x00663610): Ego_r.pdb / FableWin.pdb
    // ?GetNoAnims@CAnimationSet@@QBEJABVCCharString@@ABVCAnimFilterBase@@@Z (public const, out of line at 0x005DC290: Ego_r donor order
    // GetNoAnims / AnimExists / GetAnim = 0x0063BC30 / 0x0063BCC0 / 0x0063BD40, retail GetAnim is 0x005DC340). Declaration only.
    long GetNoAnims(const CCharString& name, const CAnimFilterBase& filter) const;   // 0x005DC290
#endif
#ifdef FABLE_RETAIL_CANIMATIONSET_QUERIES
    // Retail opt-in (agentNF8, rows 0x00662C10 / 0x00662FA0): Ego_r.pdb
    // ?GetAnimsWithNameStartingWith@CAnimationSet@@QBEXABVCCharString@@AAV?$vector@PBVCAnimationEntry@@..@std@@ABVCAnimFilterBase@@@Z (0x005DCB00)
    // and ?GetRandomLoadedAnim@CAnimationSet@@QBEPBVCAnimationEntry@@ABVCCharString@@AAK_NABVCAnimFilterBase@@@Z (0x005DCD10), out of line.
    // Declarations only (needs std::vector from stlport/fable_containers.h).
    void GetAnimsWithNameStartingWith(const CCharString& prefix, std::vector<const CAnimationEntry*>& anims, const CAnimFilterBase& filter) const;   // 0x005DCB00
    const CAnimationEntry* GetRandomLoadedAnim(const CCharString& name, unsigned long& seed, bool flag, const CAnimFilterBase& filter) const;      // 0x005DCD10
#endif
#ifdef FABLE_RETAIL_CANIMATIONSET_ISAPPROPRIATEENTRYEXISTING
    // Opt-in (row 0x00738F90; with FABLE_RETAIL_CANIMATIONSET_ANIMS): member template of the class, as in Ego_r.pdb and FableWin.pdb.
    template<class Predicate> bool IsAppropriateEntryExisting(const Predicate& predicate) const {
        for (TAnimMap::const_iterator it=Anims.begin(),end=Anims.end();it!=end;++it)
            if (predicate(it->second)) return true;
        return false;
    }
#endif
#ifdef FABLE_RETAIL_CANIMATIONSET_ANIMS
    typedef CVectorMap<unsigned long, CAnimationEntry, CKeyPairCompareLess<unsigned long, CAnimationEntry> > TAnimMap;
    // Ego_r.pdb ?FindFirstAnimWithName@CAnimationSet@@QBE (public const; retail 0x005DC020 ?FindFirstAnimWithName@CAnimationSet@@QBEPBU?$pair@KVCAnimationEntry@@@std@@ABVCCharString@@@Z,
    // returns the first pair with the name's key) and ?GetRandomAnim@CAnimationSet@@QBEABVCAnimationEntry@@ABVCCharString@@AAKABVCAnimFilterBase@@J@Z.
    TAnimMap::const_iterator FindFirstAnimWithName(const CCharString& name) const;                                   // 0x005DC020
    const CAnimationEntry& GetRandomAnim(const CCharString& name, unsigned long& seed, const CAnimFilterBase& filter,
                                         long avoidBankIndex) const;                                                 // 0x005DCC00
#ifdef FABLE_RETAIL_CANIMATIONSET_QUERY_LOADED_PASS29
private:
    bool IsAnimLoaded(const CAnimationEntry&) const;
    void BeginLoading(const CAnimationEntry&) const;
public:
#endif
    TAnimMap Anims;                                          // +0x00
#elif defined(FABLE_RETAIL_CANIMATIONSET_ANIMS_ENDS)
    // Opt-in (rows 0x00733910 / 0x00733950): the 16 bytes of Anims as the two pointers of its vector and the rest (compare, dirty). Fable.exe
    // reads begin and end there straight from the object, one before and one behind the pushes of the functor (0x0073392A, 0x00733933); the
    // accessors of _ANIMS give another order (40 trials, 64 to 83 bytes). First and Last are descriptive names.
    const std::pair<unsigned long, CAnimationEntry>* First;  // +0x00
    const std::pair<unsigned long, CAnimationEntry>* Last;   // +0x04
    unsigned char AnimsRest[8];                              // +0x08
    // Ego_r.pdb / FableWin.pdb ??$IsAppropriateEntryExisting@V..@@CAnimationSet@@QBE_NABV..@@@Z. Declaration only.
    template <class P> bool IsAppropriateEntryExisting(const P& predicate) const;    // 0x00738F90 (CIsCombatAnimAppropriateFollowingCombo)
#else
    unsigned char Anims[0x10];                               // +0x00 CVectorMap<unsigned long,CAnimationEntry,...>
#endif
    long          DefaultFlags;                              // +0x10
    long          DefaultTransitionTime;                     // +0x14
    long          DefaultDelay;                              // +0x18
#ifdef FABLE_RETAIL_CANIMATIONSET_TRANSFERBINARYIN
    CDefString    DefaultGroup;                              // +0x1c
#else
    unsigned char DefaultGroup[0x4];                         // +0x1c CDefString
#endif
};
FABLE_STATIC_ASSERT_AT(56, sizeof(CAnimationSet) == 0x20);
#endif // FABLE_ENGINE_CANIMATIONSET_H
