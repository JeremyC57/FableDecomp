// CTCTargetingSpirit::OnInitialActivate() -- the base targeting activation, then take the maximum targeting distance from the owner's targeting sub-def (its per-type distance map entry for key 0x10, 0 when absent)
// Leaf: ?OnInitialActivate@CTCTargetingSpirit@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007F98E0, length 114 bytes (padded row 128); CTCTargetingSpirit vtable 0x012419A4 slot 6
// ("vfunc_6" on CTC classes is CTCBase::OnInitialActivate).
// Callees: CTCTargetingBase::OnInitialActivate @ 0x007F59C0 (fills PTargetingDef +0x30; manifest label "CTCTargetingAI::OnInitialActivate" is the
// shared body), CDefClassBase::GetSubDef<T>(CDefPointer<const T>*) @ 0x007EA960 (owner def +0x70; manifest instantiation
// "<CAICreatureWillPowerIndicatorDef>" is a byte twin), std::map<long,float>::find(const long&) @ 0x007F9830 (iterator returned through the
// hidden pointer; manifest "std::map<int,int>::find"), the def's virtual slot 1 (destroy). Constant 0.0f @ 0x0122DEDC.
// Layout: Ego_r.pdb CTCTargetingSpirit (0x58): CTCTargetingBase 0x38, MaxTargetingDistance +0x38. The sub-def's map sits at +0x74 (STLport
// _Rb_tree: header node pointer first; the value of a node at +0x14 after the 16-byte node links and the key).
// Shape: the def pointer local is zeroed and filled by GetSubDef, read once into a named pointer (ebx) and released by hand at the end;
// `it._M_node != map._M_header` compared directly; the float is a ternary stored once.
#include "fable_compiler.h"
class CThing;
#define FABLE_RETAIL_STLP_TREE_FIND_TEMPLATE   // nfb21 (DEF64): the STLport const member-template find (0x007F9830 self, longfind1)
#include "stlport/fable_map.h"
enum ETargetingType { TARGETING_TYPE_ANY };
static FABLE_FORCEINLINE float FindDistance(const std::map<ETargetingType, float>& map, ETargetingType key)
{
    std::map<ETargetingType, float>::const_iterator it = map.find(key);
    return it != map.end() ? it->second : 0.0f;
}
struct CTargetingSpiritDef {
    virtual void v00();
    virtual void Destroy();                     // slot 1
    long RefCount;                              // +0x04
    unsigned char _pad08[0x74 - 0x08];
    std::map<ETargetingType, float> Distances;  // +0x74 (CTargetingDef::TargetingRanges)
};
template<class T> class CDefPointer { public:
    T* Object;
    CDefPointer() : Object(0) { }
};
class CDefClassBase { public:
    bool GetSubDef(CDefPointer<CTargetingSpiritDef>* out) const;   // 0x007EA960
};
void* FindDef_CDefClassBase_GetSubDef_0();   // stand-in callee of the stand-in body below
// Stand-in body (the real one is out of line in retail): it writes the out slot only inline, so VC7.1 knows the def
// pointer's address does not escape the call (the landed 0x00848730 idiom).
#pragma auto_inline(off)
__declspec(noinline) bool CDefClassBase::GetSubDef(CDefPointer<CTargetingSpiritDef>* out) const
{
    void* def = FindDef_CDefClassBase_GetSubDef_0();
    if (!def)
        return false;
    *(void**)out = def;
    return true;
}
#pragma auto_inline(on)
struct CThingDefHolder {
    unsigned char _pad00[0x70];
    CDefClassBase* PDef;                        // +0x70
};
class CTCTargetingBase { public:
    virtual void v00();                              // +0x00 (CTCBase)
    CThingDefHolder* ParentThing;               // +0x04
    unsigned char _pad08[0x38 - 0x08];
    virtual void OnInitialActivate();           // 0x007F59C0
};
struct CTCTargetingSpirit : CTCTargetingBase {
    float MaxTargetingDistance;                 // +0x38
    virtual void OnInitialActivate();
};

void CTCTargetingSpirit::OnInitialActivate()
{
    CTCTargetingBase::OnInitialActivate();
    CDefPointer<CTargetingSpiritDef> def;
    ParentThing->PDef->GetSubDef(&def);
    CTargetingSpiritDef* d = def.Object;
    MaxTargetingDistance = FindDistance(d->Distances, (ETargetingType)0x10);
    if (--d->RefCount == 0)
        d->Destroy();
}
