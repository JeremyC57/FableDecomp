// ForEachIf<CThing**, CThingFilter_IsThrownByExplosion, CApplyAdditionalExplosiveImpulseIfInsideSmearedLine>(first, last, pred, func) -- for every thing in [first, last) that is alive and whose creature-mode manager's current mode is type 0x42, apply the explosive-impulse functor
// Leaf: ??$ForEachIf@PAPAVCThing@@VCThingFilter_IsThrownByExplosion@?A0x019ccd5b@@VCApplyAdditionalExplosiveImpulseIfInsideSmearedLine@@@@YIXPAPAVCThing@@0VCThingFilter_IsThrownByExplosion@?A0x019ccd5b@@VCApplyAdditionalExplosiveImpulseIfInsideSmearedLine@@@Z
// Retail: Fable.exe @ 0x0080E5D0, 158 bytes, `__fastcall` (first in ecx, last in edx), `ret 20h` (the empty filter's 4-byte slot +
// the 0x1c-byte functor by value). Caller CTCDExplosion::UpdateExplosiveAdditionalImpulse.
// Identity: byte-identical (modulo the functor callee and its size) to the landed twin 0x0080E530; the same model ported (retry12)
// with the 7-float functor and its operator() 0x0080DA50. The parked hand335 model (a CTCMap::LowerBound helper taking
// `first = m_pFirst; len = m_pLast - m_pFirst`) lost the entry copy `mov esi,eax`: the twin's GetTC walk declares `last`,
// `first`, the count and then `it = first` (a distinct loop variable), which is what produces it.
// Callees: CTCCreatureModeManager::GetCurrentMode 0x0073A6E0 (manifest "CPixelShader::CountReferences" is propagated; named by
// the landed CCreatureAction_BeStunned::Initialise 0x008EDA10), the mode's virtual slot 1 (its type),
// CApplyAdditionalExplosiveImpulseIfInsideSmearedLine::operator()(CThing*) const 0x0080DA50.
// Layout: CThing interface bits +0x20 (type 0x31 = bit 17 of +0x24), interface CVectorMap first/last +0x44/+0x48, Dead +0x91 bit 0.
// Shape: the anonymous-namespace filter is a `__forceinline` operator() written as one `&&` guard on `return true`; HasTC is
// `if (bits & mask) return true; return false;` (a `!= 0` return gives `shr ; test cl,1`); GetTC is the `__forceinline` inline
// lower_bound walk (last, then first, the count, then `it = first`) with the `it == last || type < it->type` miss test.
// Name fix (naming kit n04, 2026-12-15): the functor is CApplyAdditionalExplosiveImpulseIfInsideSmearedLine, not ...Ring. Two sources:
//   its operator() 0x0080DA50 is the landed self ??RCApplyAdditionalExplosiveImpulseIfInsideSmearedLine@@QBEXPAVCThing@@@Z (Ego_r + FableWin
//   order SmearedLine 0x00809720 then Ring 0x00809860 = retail 0x0080DA50 / 0x0080DB70; the Ring body 0x0080DB70 tests two radii
//   +0xC / +0x10), and the functor passed by value is 0x1C bytes = SmearedLine's two C3DVectors + radius (PDB ctor ABVC3DVector@@0M),
//   while Ring's (ABVC3DVector@@MM) is the twin 0x0080E530's 0x14. Bytes unchanged.
// Name fix (agentNF6 2026-11-10): CTCCreatureModeManager::GetCurrentMode 0x0073A6E0 is ?GetCurrentMode@CTCCreatureModeManager@@QBEAAVCModeBase@1@XZ (Ego_r.pdb / FableWin.pdb; engine/CTCCreatureModeManager.h): const, returns a reference to the nested CTCCreatureModeManager::CModeBase.
#include "fable_compiler.h"
class CTCBase;

class CTCCreatureModeManager { public:
    class CModeBase {
public:
    virtual void v00();
    virtual long GetModeType();             // slot 1
};                 // CTCCreatureModeManager::CModeBase (Ego_r.pdb / FableWin.pdb nested class)              // interface type 0x31
public:
    CModeBase& GetCurrentMode() const;                // 0x0073A6E0
};
struct CInterfaceMap {                      // CVectorMap<ETCInterfaceType, CTCBase*> at CThing+0x44
    struct SEntry { long type; CTCBase* component; };
    SEntry* first;                          // +0x00
    SEntry* last;                           // +0x04
};
class CThing {
public:
    unsigned char _pad00[0x20];
    unsigned long m_presentBits[9];         // +0x20
    CInterfaceMap m_interfaces;             // +0x44
    unsigned char _pad4c[0x91 - 0x4c];
    unsigned char Dead : 1;                 // +0x91 bit 0
    bool HasTC(long type) const
    {
        if (m_presentBits[type >> 5] & (1UL << (type & 31)))
            return true;
        return false;
    }
    template <class T> FABLE_FORCEINLINE T* GetTC(long type) const
    {
        CInterfaceMap::SEntry* last = m_interfaces.last;
        CInterfaceMap::SEntry* first = m_interfaces.first;
        int count = last - first;
        CInterfaceMap::SEntry* it = first;
        while (count > 0) {
            int half = count / 2;
            if (it[half].type < type) {
                it += half + 1;
                count -= half + 1;
            } else
                count = half;
        }
        if (it == last || type < it->type)
            it = last;
        return (T*)it->component;
    }
};

namespace {
class CThingFilter_IsThrownByExplosion {
public:
    FABLE_FORCEINLINE bool operator()(CThing* thing) const
    {
        if (thing && !thing->Dead && thing->HasTC(0x31)
            && thing->GetTC<CTCCreatureModeManager>(0x31)->GetCurrentMode().GetModeType() == 0x42)
            return true;
        return false;
    }
};
}

class CApplyAdditionalExplosiveImpulseIfInsideSmearedLine { public:   // 0x1c bytes by value
    float m_data[7];                        // the PDB constructor (const C3DVector&, const C3DVector&, float): two points and a radius
    void operator()(CThing* thing) const;   // 0x0080DA50
};

template <class It, class Pred, class Func> void __fastcall ForEachIf(It first, It last, Pred pred, Func func)
{
    for (; first != last; ++first)
        if (pred(*first))
            func(*first);
}
template void __fastcall ForEachIf<CThing**, CThingFilter_IsThrownByExplosion, CApplyAdditionalExplosiveImpulseIfInsideSmearedLine>(
    CThing** first, CThing** last, CThingFilter_IsThrownByExplosion pred, CApplyAdditionalExplosiveImpulseIfInsideSmearedLine func);