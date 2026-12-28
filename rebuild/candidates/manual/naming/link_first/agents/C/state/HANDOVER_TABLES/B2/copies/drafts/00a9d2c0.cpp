// C3DMeshFileLoader::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of the header class: the
//   destructor, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GC3DMeshFileLoader@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A9D2C0, 30 bytes, thiscall, `ret 4`. Identity: slot 0 of vtable 0x0129E0D0, whose RTTI type
//   descriptor is .?AVC3DMeshFileLoader@@ (rtti-vtables-full.tsv).
// Name (NF529, 2026-11-30, NF525 PORT_SCREEN port_onto_header candidate): Ego_r.pdb + FableWin.pdb ??_GC3DMeshFileLoader@@UAEPAXI@Z; Ego_d carved names ??_EC3DMeshFileLoader@@UAEPAXI@Z, the vftable slot spelling.
//   Was ?ScalarDeletingDestructor@C3DMeshFileLoader@@QAEPAXI@Z on a row-local model; now the member VC7.1 emits for the shared
//   header class (engine/C3DMeshFileLoader.h under the existing opt-in(s) FABLE_RETAIL_CCHARSTRING+FABLE_RETAIL_CCHUNKEDFILECHUNK+FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK+FABLE_RETAIL_CCHUNKEDFILE_SETTERS+FABLE_RETAIL_CCHUNKEDFILELOADER_LOADCHUNKEDFILE+FABLE_RETAIL_C3DMESHFILE_ROOT_CTOR+FABLE_RETAIL_C3DMESHFILE_LOADER_FRIEND+FABLE_RETAIL_C3DMESHFILELOADER_LOAD+FABLE_RETAIL_CDATAINPUTSTREAM+FABLE_RETAIL_CMEMORYDATAINPUTSTREAM, defined row-side (R522-1); no header edit).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_CCHUNKEDFILE_SETTERS
#define FABLE_RETAIL_CCHUNKEDFILELOADER_LOADCHUNKEDFILE
#define FABLE_RETAIL_C3DMESHFILE_ROOT_CTOR
#define FABLE_RETAIL_C3DMESHFILE_LOADER_FRIEND
#define FABLE_RETAIL_C3DMESHFILELOADER_LOAD
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#include "engine/C3DMeshFile.h"
#include "engine/C3DMeshFileRootChunk.h"
#include "engine/C3DMeshFileLoader.h"
// The empty destructor of the base is written inline in retail: its deleting destructor 0x00AA8D10 has it expanded.
inline CChunkedFileLoader::~CChunkedFileLoader()
{
}
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit this class's vftable and its scalar deleting destructor (the row's leaf).
// Internal to this TU (anonymous namespace, so no two rows define the same harness symbol); never called.
void EmitC3DMeshFileLoaderDeletingDestructor(const C3DMeshFileLoader* p)
{
    delete new C3DMeshFileLoader(*p);   // implicit copy constructor (rulings NF526-1, NF528-2)
}
}
