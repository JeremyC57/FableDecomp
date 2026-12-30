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
#define FABLE_RETAIL_CTCTAVERNGAME_VECTORS
#define FABLE_RETAIL_CTCTAVERNGAME_CLEARBOX_DECL
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_CLEAR_FORCEINLINE
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_ASSIGN_FORCEINLINE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN_FORCEINLINE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CEnginePrimitiveHandle.h"
namespace NUISystem { class CComponent; }
#include "engine/CTCTavernGame.h"

void CTCTavernGame::ClearBox()
{
    for (CEnginePrimitiveHandle* h = BoxHandles.begin(); h != BoxHandles.end(); ++h)
        h->Clear();
    BoxHandles.clear();
}
