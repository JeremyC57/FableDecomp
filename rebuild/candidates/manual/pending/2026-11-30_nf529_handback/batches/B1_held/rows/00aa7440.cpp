// C3DMeshFileXLoader::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of the header class: the
//   destructor, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GC3DMeshFileXLoader@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AA7440, 30 bytes, thiscall, `ret 4`. Identity: slot 0 of vtable 0x0129E450, whose RTTI type
//   descriptor is .?AVC3DMeshFileXLoader@@ (rtti-vtables-full.tsv).
// Name (NF529, 2026-11-30, NF525 PORT_SCREEN port_onto_header candidate): FableWin.pdb ??_GC3DMeshFileXLoader@@UAEPAXI@Z; Ego_d carved names ??_EC3DMeshFileXLoader@@UAEPAXI@Z, the vftable slot spelling.
//   Was ?C3DMeshFileXLoader_scalar_deleting_destructor@@YIPAXPAVC3DMeshFileXLoader@@HI@Z on a row-local model; now the member VC7.1 emits for the shared
//   header class (engine/C3DMeshFileXLoader.h under the existing opt-in(s) FABLE_RETAIL_CCHUNKEDFILECHUNK+FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK+FABLE_RETAIL_C3DMESHFILEXBOUNDINGSPHERECHUNK+FABLE_RETAIL_C3DMESHFILEXBOUNDINGBOXCHUNK+FABLE_RETAIL_C3DMESHFILEXUVTANGENTCHUNK+FABLE_RETAIL_C3DMESHFILEXMAPPINGINFOCHUNK+FABLE_RETAIL_C3DMESHFILEXVERTEXDATACHUNK+FABLE_RETAIL_C3DMESHFILEXTRIANGLESTRIPCHUNK+FABLE_RETAIL_C3DMESHFILEXTEXTUREINDEXCHUNK+FABLE_RETAIL_C3DMESHFILEXANIMATEDPRIMITIVECHUNK+FABLE_RETAIL_C3DMESHFILETRIANGLESCHUNK, defined row-side (R522-1); no header edit).
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_C3DMESHFILEXBOUNDINGSPHERECHUNK
#define FABLE_RETAIL_C3DMESHFILEXBOUNDINGBOXCHUNK
#define FABLE_RETAIL_C3DMESHFILEXUVTANGENTCHUNK
#define FABLE_RETAIL_C3DMESHFILEXMAPPINGINFOCHUNK
#define FABLE_RETAIL_C3DMESHFILEXVERTEXDATACHUNK
#define FABLE_RETAIL_C3DMESHFILEXTRIANGLESTRIPCHUNK
#define FABLE_RETAIL_C3DMESHFILEXTEXTUREINDEXCHUNK
#define FABLE_RETAIL_C3DMESHFILEXANIMATEDPRIMITIVECHUNK
#define FABLE_RETAIL_C3DMESHFILETRIANGLESCHUNK
#include "engine/C3DMeshFileXLoader.h"
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit this class's vftable and its scalar deleting destructor (the row's leaf).
// Internal to this TU (anonymous namespace, so no two rows define the same harness symbol); never called.
void EmitC3DMeshFileXLoaderDeletingDestructor(const C3DMeshFileXLoader* p)
{
    delete new C3DMeshFileXLoader(*p);   // implicit copy constructor (rulings NF526-1, NF528-2)
}
}
