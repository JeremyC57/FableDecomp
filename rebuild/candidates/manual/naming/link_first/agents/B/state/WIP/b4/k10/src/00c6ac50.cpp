// CSalBaseReverb::~CSalBaseReverb() -- empty: only the store of the CCodaObjectBase vftable by the inlined base destructor is left
// Leaf: ??1CSalBaseReverb@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C6AC50, 7 bytes. Called by ~CSalOpenALReverb 0x00C71CF0, by 0x00C54110 and by the deleting destructor 0x00C6AD90.
// Name: GameCODA SDK 2.10 CODAApi.lib SalBaseReverb.obj (one source, descriptive line). Was the shared stand-in ??1T@@QAE@XZ.
// Form: written out of line, as it is landed. The bytes do not show whether retail declared the destructor: with nothing called before the inlined base
//   destructor the store of the class's own table is dead, and the written and the implicit form compile to the same 7 bytes.
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#define FABLE_RETAIL_CSALREVERB_INLINE_DTOR
#include "engine/CSalOpenALReverb.h"

CSalBaseReverb::~CSalBaseReverb()
{
}
