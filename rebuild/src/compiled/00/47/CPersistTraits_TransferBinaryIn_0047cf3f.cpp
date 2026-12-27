// CPersistTraits<C3DVector>::TransferBinaryIn(CMemoryDataInputStream& is, C3DVector& value) -- reads a C3DVector from the binary stream (0x009950F0, by value) and stores it through the output reference
// Leaf: ?TransferBinaryIn@?$CPersistTraits@VC3DVector@@@@QAEXAAVCMemoryDataInputStream@@AAVC3DVector@@@Z
// Class (account C, 2026-12-26): on engine/CPersistTraits.h and engine/CMemoryDataInputStream.h, without its own copies of the classes; the name with its two references is FableWin.pdb's.
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CPERSISTTRAITS_C3DVECTOR
#define FABLE_RETAIL_CPERSISTTRAITS_C3DVECTOR_BINARYIN   // the body
#include "engine/C3DVector.h"
#include "engine/CDataOutputStream.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CPersistTraits.h"
#pragma inline_depth(0)
void ReferenceReader(CPersistTraits<C3DVector>& traits, CMemoryDataInputStream& stream, C3DVector& value) { traits.TransferBinaryIn(stream, value); }   // Fidelity: scaffolding, not retail; unused: a call of it, so that the compiler writes it out of line
#pragma inline_depth()
