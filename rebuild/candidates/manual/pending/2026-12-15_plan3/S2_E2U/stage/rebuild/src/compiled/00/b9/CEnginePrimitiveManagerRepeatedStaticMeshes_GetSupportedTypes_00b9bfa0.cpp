// CEnginePrimitiveManagerRepeatedStaticMeshes::GetSupportedTypes(CRetailVector_dword& types) -- types.push_back(0x2a) with the retail push_back inlined (InsertGrow @ 0x00440990 when full)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B9BFA0, length 62 bytes.
// Callees: the reallocating insert @ 0x00440990. Shape: the landed PushBackConstant family: a named local value (addressable for the insert's reference argument),
// stored in place when there is room, else handed to the insert with the empty tag temporary homed in the dead argument slot; `this` is unused (`ret 4`).
// Leaf: ?GetSupportedTypes@CEnginePrimitiveManagerRepeatedStaticMeshes@@UBEXAAVCEnginePrimitiveTypeList@@@Z
// Name fix (PLAN3 S2_E2U, RTTI vtable slot + Ego_r.pdb): the member is virtual in retail (its vftable slot, RTTI class CEnginePrimitiveManagerRepeatedStaticMeshes); the local model
//   declares it public virtual const, taking the PDB `CEnginePrimitiveTypeList&` (forward-declared) that the body fills through the row's
//   CRetailVector_dword view; the model has no data members, so nothing moves.
#include <new>

struct SScalarTag { SScalarTag() { } };

struct CRetailVector_dword {
    long* first;
    long* last;
    long* end;
    void InsertGrow(long* where, const long& value, const SScalarTag& tag, unsigned long count, bool noTail);   // 0x00440990
    void push_back(const long& value)
    {
        if (last != end) {
            new (last) long(value);
            ++last;
        }
        else
            InsertGrow(last, value, SScalarTag(), 1, true);
    }
};

class CEnginePrimitiveTypeList;
class CEnginePrimitiveManagerRepeatedStaticMeshes { public:
    virtual void GetSupportedTypes(CEnginePrimitiveTypeList& list) const;
};

void CEnginePrimitiveManagerRepeatedStaticMeshes::GetSupportedTypes(CEnginePrimitiveTypeList& list) const
{
    CRetailVector_dword& types = reinterpret_cast<CRetailVector_dword&>(list);
    long value = 0x2a;
    types.push_back(value);
}