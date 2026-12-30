// CTCSkeletalMorph::AddSkeletalMorph(long type, const CCharString& name, float value) -- append a skeletal-morph entry built from the arguments to the component's morph array and mark the morph as changed
// Leaf: ?AddSkeletalMorph@CTCSkeletalMorph@@QAEXJABVCCharString@@M@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00786670, 131 bytes (+ int3 padding to 144), __fastcall `ret 0Ch`.
// Identity: Ego_r.pdb `?AddSkeletalMorph@CTCSkeletalMorph@@QAEXJABVCCharString@@M@Z`; callers 0x0071E0D3, 0x00728331,
//   0x00786907 (CTCSkeletalMorph::OnCreate).
// Callees: CCharString copy constructor @ 0x0099EC30 (x2: the temporary entry, then the placement copy),
//   _M_insert_overflow(pos, x, __false_type, 1, true) @ 0x00787380, ~CCharString @ 0x0099EAE0.
// Layout: retail CTCSkeletalMorph: Changed +0x0c, Morphs +0x10 (CArray<CSkeletalMorph> = 12-byte STLport vector; the
//   PDB's CArray is 16 bytes), PSkeletalMorph +0x1c; CSkeletalMorph(long, const CCharString&, float) is 12 bytes.
// Shape: `Morphs.push_back(CSkeletalMorph(type, name, value)); Changed = true;` -- the temporary entry is built in the
//   frame (type stored around the name's copy constructor, value after it), CArray::push_back (out of line as
//   0x00787500) is inlined: placement copy under VC's null test, `add dword ptr [esi+4],0Ch`, or the overflow call with
//   the empty __false_type homed in the dead `type` argument slot; the temporary's name dies before `Changed = true`.
// Label correction: catalogued as `Vector_PushBack_TextureMorph`; the body is CTCSkeletalMorph::AddSkeletalMorph.
class CThing;

class CCharString { public:
    void* PStringData;
    CCharString(const CCharString& other);               // 0x0099EC30
    ~CCharString();                                      // 0x0099EAE0
};

#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY   // 0x00787380
#include "stlport/fable_containers.h"

class CTCBase {
public:
    virtual ~CTCBase();
    CThing* ParentThing;                                 // +0x04
    bool    ToBeRemoved;                                 // +0x08
    bool    IsInGlobalUpdateTCs;                         // +0x09
};

class C3DSkeletalMorph;
#include "engine/CCountedPointer.h"

class CTCSkeletalMorph : public CTCBase {
public:
    class CSkeletalMorph { public:                              // 12 bytes
        long        Type;                                // +0x00
        CCharString Name;                                // +0x04
        float       Value;                               // +0x08
        CSkeletalMorph(long type, const CCharString& name, float value) : Type(type), Name(name), Value(value) { }
        CSkeletalMorph(const CSkeletalMorph& o) : Type(o.Type), Name(o.Name), Value(o.Value) { }
    };

    bool                              Changed;           // +0x0c
    std::vector<CSkeletalMorph>            Morphs;            // +0x10
    CCountedPointer<C3DSkeletalMorph> PSkeletalMorph;    // +0x1c

    void AddSkeletalMorph(long type, const CCharString& name, float value);
};


void CTCSkeletalMorph::AddSkeletalMorph(long type, const CCharString& name, float value)
{
    Morphs.push_back(CSkeletalMorph(type, name, value));
    Changed = true;
}
