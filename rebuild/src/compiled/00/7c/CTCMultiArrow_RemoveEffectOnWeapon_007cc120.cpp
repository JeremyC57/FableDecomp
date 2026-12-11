// CTCMultiArrow::RemoveEffectOnWeapon(CThing* weapon) -- once: if the weapon is alive and has a graphic appearance (interface 0x5B), clear this ability's mesh effect and tint from it; then mark the effect removed
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 2 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). By-value members re-padded to the header layout (re-padded by-value maps +8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007CC120, length 102 bytes (`ret 4`).
// Callees: CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound @ 0x0040F020 (inlined GetInterface, type 0x5B = bit 27 of CThing+0x28),
// NGraphicAppearance::CTCGraphicAppearance::ClearHighlighted(void* key) @ 0x004BFFC0 and RemoveTintColour(void* owner) @ 0x004BFAE0 (key = this).
// Layout: PDB CTCMultiArrow (0x4C; retail 0x48 with a 12-byte vector): RemovedEffect +0x20 (PDB offset).
// Shape: IS_ALIVE `&&` the out-pointer GetInterface; RemovedEffect set on every path past the first test.
// Callee respell (C32X, 2026-12-11, unit RESPELL:004bffc0): the class is NGraphicAppearance::CTCGraphicAppearance (PDB), so both calls
//   take the namespace: 0x004BFFC0 was spelt ?ClearMeshEffect@CTCGraphicAppearance@@QAEXPAX@Z (the real ClearMeshEffect is 0x004BFE20), now
//   its PDB name ?ClearHighlighted@CTCGraphicAppearance@NGraphicAppearance@@QAEXPAX@Z; 0x004BFAE0 is
//   ?RemoveTintColour@CTCGraphicAppearance@NGraphicAppearance@@QAEXPAX@Z (Ego_r + FableWin; bound, witness 0x007CE390).
#include "fable_compiler.h"
class CTCBase;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
class CThing {
public:
    unsigned char _pad00[0x20];
    unsigned long m_presentBits[9];             // +0x20
    CInterfaceMap m_interfaces;                 // +0x44
    unsigned char _pad54[0x3d];
    unsigned char m_flags91;                    // +0x91 bit 0: dead
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType)
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
            CInterfaceMap* map = &m_interfaces;
            CInterfaceMap::value_type* it = map->LowerBound(type);
            if (it == map->end() || interfaceType < it->first)
                it = map->end();
            *ppOut = (T*)it->second;
            return true;
        }
        return false;
    }
    void Kill(bool immediately);                // 0x004C9B80
};
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
template<class T> struct CRetailVector {        // STLport vector<T> (12 bytes)
    T* _M_start;
    T* _M_finish;
    T* _M_end_of_storage;
    T* begin() const { return _M_start; }
    unsigned long size() const { return (unsigned long)(_M_finish - _M_start); }
    T& operator[](unsigned long n) const { return *(begin() + n); }
};
namespace NGraphicAppearance {
struct CTCGraphicAppearance {
    void ClearHighlighted(void* key);           // 0x004BFFC0
    void RemoveTintColour(void* owner);         // 0x004BFAE0
};
}
class CTCMultiArrow { public:
    virtual void v00();
    CThing* ParentThing;                        // +0x04 (CTCBase)
    unsigned char _base08[4];
    void* PDef;                                 // +0x0c CDefPointer<CSpecialAbilitiesMultiArrowDef const>
    long NumberOfShots;                         // +0x10
    long NumberInVolley;                        // +0x14
    long NumOfVolleys;                          // +0x18
    long SpellLevel;                            // +0x1c
    bool RemovedEffect;                         // +0x20
    void RemoveEffectOnWeapon(CThing* weapon);
};

void CTCMultiArrow::RemoveEffectOnWeapon(CThing* weapon)
{
    if (!RemovedEffect) {
        NGraphicAppearance::CTCGraphicAppearance* appearance;
        if (weapon && !(weapon->m_flags91 & 1) && weapon->GetInterface(&appearance, 0x5b)) {
            appearance->ClearHighlighted(this);
            appearance->RemoveTintColour(this);
        }
        RemovedEffect = true;
    }
}