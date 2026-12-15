// CEnginePrimitiveManagerStaticMeshesBase::GetSupportedTypes(CArray<EEnginePrimitiveType>&) -- report the three primitive types this manager handles (8, 0xa, 0xc) by appending them to the caller's type list
// Leaf: ?GetSupportedTypes@CEnginePrimitiveManagerStaticMeshesBase@@UBEXAAVCEnginePrimitiveTypeList@@@Z
// Name fix (PLAN3 S2_E2U, RTTI vtable slot + Ego_r.pdb): the member is virtual in retail (its vftable slot, RTTI class CEnginePrimitiveManagerStaticMeshesBase); the local model
//   declares it public virtual const, taking the PDB `CEnginePrimitiveTypeList&` (forward-declared) that the body fills through the row's
//   CRetailVector_dword view; the model has no data members, so nothing moves.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BA6EF0, 176 bytes (+ int3 padding), `ret 4` (`this` unused). Header: engine/CEnginePrimitiveManagerStaticMeshesBase.h (`this` is never read).
// Callees: the retail vector<long>::_M_insert_overflow / InsertGrow 0x00440990 (as the landed single-type siblings 0x00B9BFA0
//   and 0x00BE1A80).
// Shape: three inline push_backs of named constant locals (the first homed in the `push ecx` word, the later two in the dead
//   `types` argument slot); the empty __true_type tag passed by const reference to each overflow call.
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
void* GrowVectorStorage_s7(void* vector, unsigned long count);
#pragma auto_inline(off)
// Same-TU body of the vector growth template (InsertGrow, instantiated in retail's TU): reads the value through its const
// reference into the new storage and never touches the empty tag (the landed push_back idiom).
__declspec(noinline) void CRetailVector_dword::InsertGrow(long* where, const long& value, const SScalarTag& tag, unsigned long count, bool noTail)
{
    long* p = (long*)GrowVectorStorage_s7(this, count);
    if (p)
        *p = value;
    
}
#pragma auto_inline(on)

class CEnginePrimitiveTypeList;
struct CEnginePrimitiveManagerStaticMeshesBase {
    virtual void GetSupportedTypes(CEnginePrimitiveTypeList& list) const;
};

void CEnginePrimitiveManagerStaticMeshesBase::GetSupportedTypes(CEnginePrimitiveTypeList& list) const
{
    CRetailVector_dword& types = reinterpret_cast<CRetailVector_dword&>(list);
    {
        long type = 8;
        types.push_back(type);
    }
    {
        long type = 0xa;
        types.push_back(type);
    }
    {
        long type = 0xc;
        types.push_back(type);
    }
}