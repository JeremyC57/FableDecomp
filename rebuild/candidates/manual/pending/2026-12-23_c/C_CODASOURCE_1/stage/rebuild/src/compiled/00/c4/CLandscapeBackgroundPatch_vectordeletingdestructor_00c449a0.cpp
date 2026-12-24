// CCoda2DSource::`scalar deleting destructor'(unsigned int flags) -- destroy one 2D source, then free it for flag 1
// Leaf: ??_GCCoda2DSource@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C449A0, 30 bytes, `ret 4`; unreferenced in retail (no call, no data).
// Name: the function calls ~CCoda2DSource 0x00C3D0D0 and frees through the class operator delete (CodaFree 0x00C3C370). It stands between the
//   methods of CCoda2DSource (0x00C44720 to 0x00C44800 before it; slot 3 of its vftable, 0x00C449C0, after it). The compiler makes
//   it with the vftable 0x012B7B88 of the GameCODA class. Slot 0 holds the array form ??_ECCoda2DSource 0x00C3D8B0, which the landed
//   CCodaContext::Create 0x00C3DFD0 needs for `new CCoda2DSource[n]`. No PDB covers GameCODA (descriptive_names.tsv line).
// Callees: ~CCoda2DSource 0x00C3D0D0, CodaFree 0x00C3C370.
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR  // slot 0 of the base tables as in 0x00C3C840
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE   // CCodaObjectBase::operator delete
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE        // CCodaSource::Release, slot 4
#define FABLE_RETAIL_CCODACONTEXT_CREATE2D        // Create, slot 3
#define FABLE_RETAIL_CCODASOURCE_EAX              // slots 5 to 8
#define FABLE_RETAIL_CCODASOURCE_FILTERS
#define FABLE_RETAIL_CCODASOURCE_INLINE_QUERIES
#define FABLE_RETAIL_CCODA2DSOURCE_FILTERS
#define FABLE_RETAIL_CCODA2DSOURCE_EFFECTIVEGAIN
#define FABLE_RETAIL_CCODASOURCE_ALLOCATEVOICE
#define FABLE_RETAIL_CCODA2DSOURCE_ALLOCATEVOICE
#include <new>
#include "engine/CCoda2DSource.h"
// Fidelity: scaffolding, not retail: a constructor use, so that the compiler emits the vftable and with it this function.
namespace {
void CopySource(const CCoda2DSource& other, void* place) { ::new (place) CCoda2DSource(other); }
}
