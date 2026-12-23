// C3DMeshFileEngineMaterialChunk::CMapFilenames::CMapFilenames() -- the chunk record's name set: the dword at +4 set to 1 (the inline constructor of a `novtable` polymorphic base, so the store precedes this class's vtable store and the first string's `lea`), this class's vtable (0x0129EFBC), then the four CCharStrings at +8..+0x14 default-constructed (0x0099E4B0)
// Leaf: ??0CMapFilenames@C3DMeshFileEngineMaterialChunk@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AC5190, length 64 bytes.
// Callees: CCharString::CCharString @ 0x0099E4B0. Vtable 0x0129EFBC names the class (rtti-vtables.tsv). Shape: `this` in esi, the +4 store scheduled before the vtable store, `ret`.
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DMESHFILEENGINEMATERIALCHUNK
#include "engine/C3DMeshFileEngineMaterialChunk.h"

// The constructor is inline in the shared header; VC7.1 writes it out where its address is needed (the array constructor helper).
// Fidelity: scaffolding, not retail.
namespace { C3DMeshFileEngineMaterialChunk::CMapFilenames* EmitMapFilenames() { return new C3DMeshFileEngineMaterialChunk::CMapFilenames[2]; } }
