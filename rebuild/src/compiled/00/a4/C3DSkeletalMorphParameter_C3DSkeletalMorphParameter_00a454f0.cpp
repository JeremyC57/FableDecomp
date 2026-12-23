// C3DSkeletalMorphParameter::C3DSkeletalMorphParameter(const C3DSkeletalMorphTarget& positive, const C3DSkeletalMorphTarget& negative) -- create the shared target pair, copy both targets in, mark it valid and start at value 0
// Leaf: ??0C3DSkeletalMorphParameter@@QAE@ABVC3DSkeletalMorphTarget@@0@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members Object->Data, Block->Info are the header CCountedPointer's (same offsets).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A454F0, length 172 bytes (`ret 8`). Vtable 0x0129D490 (rtti-vtables:
// C3DSkeletalMorphParameter slot 0 = 0x00A46420). Animation/mesh layer.
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable @ 0x0099A2F0 (polymorphic root), operator new @ 0x00BFEA1A (0x24 bytes = retail CShared),
// CCharString::CCharString() @ 0x0099E4B0, CCountedPointer<CShared>::Reset(CShared*) @ 0x00A47060 (manifest names the
// CIPhysicsFacesSegmentBase instantiation), CCharString::operator= @ 0x0099EFB0, CArray<C3DSkeletalBoneMorph>::operator=
// @ 0x00A46790 (manifest "CCombatWheel::operator_assign" is propagated).
// Retail offsets: CurrentValue +0x04, SkeletalMorph +0x08, SharedData +0x0c {Object, block}; CShared = PositiveTarget
// +0x00, NegativeTarget +0x10 (each 0x10: Name + 12-byte bone-morph array), Valid +0x20.
// Shape: the bone-morph arrays use the STLport `_Vector_base` + `_STLP_alloc_proxy` model (fixes the `lea` of the
// second target before its last zero store); one `xor ebp,ebp` zero for every zero store; the counted pointer zeroes inline before the allocation; the
// target assignment is an inline memberwise operator= (Name, then BoneMorphs); CurrentValue/SkeletalMorph are body
// assignments after the copies.
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY   // the deleter is the landed row (C3DSkeletalMorphParameter::CShared 0x00A47040): only declared here
#include "fable_compiler.h"
class CCharString
{ public:
    void* PStringData;
    CCharString();                                  // 0x0099E4B0
    const CCharString& operator=(const CCharString& other);   // 0x0099EFB0
};

class C3DSkeletalBoneMorph;

template <class T> struct _STLP_alloc_proxy        // STLport allocator proxy holding end_of_storage
{
    T* _M_data;
    _STLP_alloc_proxy(T* p) : _M_data(p) { }
};

template <class T> struct _Vector_base
{
    T* _M_start;
    T* _M_finish;
    _STLP_alloc_proxy<T> _M_end_of_storage;
    _Vector_base() : _M_start(0), _M_finish(0), _M_end_of_storage(0) { }
};

struct CBoneMorphArray : _Vector_base<C3DSkeletalBoneMorph>   // CArray<C3DSkeletalBoneMorph>
{
    CBoneMorphArray& operator=(const CBoneMorphArray& other);   // 0x00A46790
};

class C3DSkeletalMorphTarget                       // retail 0x10 bytes
{ public:
    CCharString Name;                               // +0x00
    CBoneMorphArray BoneMorphs;                     // +0x04
    FABLE_FORCEINLINE C3DSkeletalMorphTarget& operator=(const C3DSkeletalMorphTarget& other)
    {
        Name = other.Name;
        BoneMorphs = other.BoneMorphs;
        return *this;
    }
};

class CBaseClassNonCopyable {
protected:
    virtual ~CBaseClassNonCopyable();   // 0x0099A300
    CBaseClassNonCopyable();                                        // 0x0099A2F0
};

#include "engine/CCountedPointer.h"

class C3DSkeletalMorph;

class C3DSkeletalMorphParameter : public CBaseClassNonCopyable            // vtable 0x0129D490
{ public:
    class CShared                                  // retail 0x24 bytes
    { public:
        C3DSkeletalMorphTarget PositiveTarget;      // +0x00
        C3DSkeletalMorphTarget NegativeTarget;      // +0x10
        bool Valid;                                 // +0x20
    };
    float CurrentValue;                             // +0x04
    C3DSkeletalMorph* SkeletalMorph;                // +0x08
    CCountedPointer<CShared> SharedData;            // +0x0c
    C3DSkeletalMorphParameter(const C3DSkeletalMorphTarget& positive, const C3DSkeletalMorphTarget& negative);
};

C3DSkeletalMorphParameter::C3DSkeletalMorphParameter(const C3DSkeletalMorphTarget& positive,
                                                     const C3DSkeletalMorphTarget& negative)
{
    SharedData.Reset(new CShared);
    SharedData->PositiveTarget = positive;
    SharedData->NegativeTarget = negative;
    SharedData->Valid = true;
    CurrentValue = 0;
    SkeletalMorph = 0;
}