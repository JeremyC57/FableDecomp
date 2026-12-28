// CTCVillage::RemoveTimedoutCrimes() -- drops every crime handle the hero's deed log no longer knows (the deed timed out); with no crimes left the village is no longer the hero's enemy because of crime
// Leaf: RemoveTimedoutCrimes
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: the empty local std::bitset stand-in is the STLport bitset<274> (36 bytes) of stlport/fable_containers.h, test() declared only under FABLE_RETAIL_STLP_BITSET_TEST_DECL (retail calls 0x00410DE0); bitset pad _pad24[0x20] removed.
// Naming wave 18: the interface-presence stand-in CBitset is std::bitset<274> (STLport 4.6); its test is ?test@?$bitset@$0BBC@@std@@QBE_NI@Z (name-only).
// Naming wave 18: the global stand-in g_pMainGameComponent (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0065A7A9, 169 bytes (plain `ret`, `leave`): frame-pointer size TU,
// `#pragma optimize("y", off)` + `#pragma optimize("s", on)`. Ego_r.pdb `?RemoveTimedoutCrimes@CTCVillage@@QAEXXZ`.
// Callees: CWorld::PeekMyPlayer() const 0x0049D9D0 (CMainGameComponent::Get() 0x013B86A0 +0x24); CPlayer::GetPControlledCreature()
//          0x00487DC0; std::bitset<>::test(size_t) const 0x00410DE0 (interface 0x51); CVectorMap<ETCInterfaceType,
//          CTCBase*>::LowerBound 0x0040F020; the STLport tree increment Successor 0x004292C0 (`__cdecl`);
//          CTCHeroOpinionDeedLog::GetDeedFromHandle(long) 0x006C58F0; set<long>::erase(iterator) 0x00638D70 (the iterator
//          by value, built in its argument slot).
// Layout: retail CTCVillage PlayersCrimes (set<long>: header node, node count) +0x64/+0x68, IsEnemyBecauseOfCrime +0x7c
//         (PDB +0x108).
// Shape: the deed log comes from the unchecked out-parameter GetInterface (its address taken, so it lives in a frame word); the set is reached through a named pointer local (ebx, so `this` is
//        spilled to [ebp-8]); end() is cached (edi); the walk is the landed RemoveApologiseableCrimes 0x0065CE56 shape: a
//        separate `next` copy (kept in the lookup key's frame word) advanced before the lookup, the current node erased
//        when its deed is gone, then `it = next` (the `crime = it; ++it` and `it++` forms keep `next` in a register and
//        shrink the frame); the iterator has a user copy
//        constructor so erase's by-value argument is built in place (`push ecx ; mov eax,esp ; mov [eax],esi`).
#pragma optimize("s", on)
class CTCBase;

#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_STLP_SET                      // nfb21 (DEF64): STLport set begin() / end() / size()
#define FABLE_RETAIL_STLP_TREE_ERASE               // the tree erase(iterator), declared only (0x00638D70)
#define FABLE_RETAIL_UI_SET_ERASE_POSITION_PASS30  // STLport _set.h erase(iterator): `_M_t.erase((_Rep_iterator&)pos)`
#define FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29    // _Rb_global<bool>::_M_increment declared only (0x004292C0)
#include "stlport/fable_map.h"
#include "engine/CVectorMap.h"
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "engine/CThing.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CThingPlayerCreature : public CThing { };

class CPlayer { public:
    CThingPlayerCreature* GetPControlledCreature() const;                     // 0x00487DC0
};
class CWorld {
public:
    CPlayer const* PeekMyPlayer() const;   // 0x0049D9D0 (Ego_r.pdb ?PeekMyPlayer@CWorld@@QBEPBVCPlayer@@XZ)
private:           // 0x0049D9D0
};
class CMainGameComponent {
protected:
    static CMainGameComponent* PMainGameComponent;      // 0x013B86A0 ?PMainGameComponent@CMainGameComponent@@1PAV1@A (protected static; ESTABLISHED_SPELLINGS)
public:
    static CMainGameComponent* __fastcall Get() { return PMainGameComponent; }   // Ego_r / FableWin ?Get@CMainGameComponent@@SIPAV1@XZ (inline)
private: public:
    unsigned char _pad[0x24];
    CWorld*       World;                        // +0x24
};

class COpinionDeed { public:
    long DeedType;                              // +0x00 EOpinionDeedType
};
class CTCHeroOpinionDeedLog { public: COpinionDeed const* GetDeedFromHandle(long a0) const; private:   // 0x006C58F0
};

class CTCVillage { public:
    unsigned char _pad_0x00[0x64];
    std::set<long> PlayersCrimes;               // +0x64 (retail STLport set<long>, 12 bytes)
    unsigned char _pad_0x70[0xc];
    bool          IsEnemyBecauseOfCrime;        // +0x7c
    void RemoveTimedoutCrimes();
};

void CTCVillage::RemoveTimedoutCrimes()
{
    CThing* hero = ((CPlayer*)((CWorld*)(CMainGameComponent::Get()->World))->PeekMyPlayer())->GetPControlledCreature();
    if (hero) {
        CTCHeroOpinionDeedLog* log;
        hero->GetTC(TCI_HERO_OPINION_DEED_LOG, &log);
        std::set<long>* crimes = &PlayersCrimes;
        std::set<long>::iterator end = crimes->end();
        std::set<long>::iterator it = crimes->begin();
        std::set<long>::iterator next = it;
        while (it._M_node != end._M_node) {     // the node words compared in place: this size-optimised TU must not emit its own operator!= copy (retail keeps the /O2 one, 0x0041C830)
            ++next;
            if (!((COpinionDeed*)log->GetDeedFromHandle(*it)))
                crimes->erase(it);
            it = next;
        }
    }
    if (PlayersCrimes.size() == 0)
        IsEnemyBecauseOfCrime = false;
}

#ifdef _MSC_VER
#pragma optimize("", on)   // mode at the end of the file = mode of the template copies: speed
#endif
