// CTCTavernGame::ClearBox() -- release every box primitive handle (telling the primitive when the last handle goes), then empty the box-handle vector
// Leaf: ?ClearBox@CTCTavernGame@@IAEXXZ
// NF236 (2026-11-22, q12667): leaf-only self respell onto the Ego_r.pdb + FableWin.pdb spelling (access); every landed binder binds it after this hand-back.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005EC5C0, length 136 bytes (padded row 144).
// Callees: the primitive's virtual slot 3 (+0xC, passed the handle, when this is the last handle) and slot 1 (destroy, at refcount 0); STLport
// __copy<CEnginePrimitiveHandle*>(first, last, result, const random_access_iterator_tag&, int*) @ 0x00440260 (__fastcall, `ret 0Ch`;
// manifest "_Move<CEnginePrimitiveHandle*,CEnginePrimitiveHandle*>"); CEnginePrimitiveHandle virtual destructor (slot 0, explicit call with
// flags 0) per erased element.
// Layout (retail; PDB 16-byte vectors are 12 here): BoxHandles (vector<CEnginePrimitiveHandle>) +0x50/+0x54/+0x58 (PDB +0x5C).
// CEnginePrimitiveHandle (8 bytes): vptr + the counted engine primitive (count at +4).
// Shape: the handle reset is an inline member (`if (GetRefCount() == 1) P->slot3(this); if (p = P) { release; P = 0; } P = 0;` with the
// null-safe GetRefCount -- `P && P->count == 1` hoists the 1 into ebp -- and the release through a pointer local); the clear is
// the inline STLport `erase(begin(), end())`: `__copy(last, finish, first, tag, (int*)0)`, the range destroy, then `finish = i`.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CTCTAVERNGAME
#define FABLE_RETAIL_CTCTAVERNGAME_DRAW_PASS27
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_CLEAR_FORCEINLINE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CTCTavernGame.h"

namespace std {
template <> CEnginePrimitiveHandle* FABLE_FASTCALL __copy(CEnginePrimitiveHandle* first, CEnginePrimitiveHandle* last, CEnginePrimitiveHandle* result,
                                                          const random_access_iterator_tag&, int*);   // 0x00440260
}

struct CHandleVector {                          // vector<CEnginePrimitiveHandle> (12 bytes): the erase of the shared header would leave a copy beside its home 0x00440D70
    CEnginePrimitiveHandle* _M_start;
    CEnginePrimitiveHandle* _M_finish;
    CEnginePrimitiveHandle* _M_end_of_storage;
    CEnginePrimitiveHandle* begin() { return _M_start; }
    CEnginePrimitiveHandle* end() { return _M_finish; }
    static void _Destroy(CEnginePrimitiveHandle* first, CEnginePrimitiveHandle* last)
    {
        for (; first != last; ++first)
            first->~CEnginePrimitiveHandle();
    }
    CEnginePrimitiveHandle* erase(CEnginePrimitiveHandle* first, CEnginePrimitiveHandle* last)
    {
        CEnginePrimitiveHandle* i = std::__copy(last, _M_finish, first, std::random_access_iterator_tag(), (int*)0);
        _Destroy(i, _M_finish);
        _M_finish = i;
        return first;
    }
    void clear() { erase(begin(), end()); }
};

void CTCTavernGame::ClearBox()
{
    CHandleVector& handles = reinterpret_cast<CHandleVector&>(BoxHandles);
    for (CEnginePrimitiveHandle* h = handles.begin(); h != handles.end(); ++h)
        h->Clear();
    handles.clear();
}
