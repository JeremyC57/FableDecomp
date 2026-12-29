// CPersistTraits<CIntelligentPointer<CThing> >::TransferBinaryOut(CDataOutputStream&, CIntelligentPointer<CThing>&) -- write the pointed-to thing's UniqueID, or 0 when the pointer is empty
// Leaf: ?TransferBinaryOut@?$CPersistTraits@V?$CIntelligentPointer@VCThing@@@@@@QAEXAAVCDataOutputStream@@AAV?$CIntelligentPointer@VCThing@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006C52D0, 52 bytes (+ int3 padding), `ret 8` (__fastcall, the empty traits `this` is unused).
// Form: as row 0x006C5310 (the same template function), shared headers.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_READ_ISVALIDPOSITION
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CPERSISTTRAITS_BOOL_CLASS
#define FABLE_RETAIL_GFSERIALISEVECTORBINARYIN
#define FABLE_RETAIL_GFSERIALISEVECTORBINARYOUT
#define FABLE_RETAIL_POST_DEED_PASS29
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CPERSISTTRAITS_CINTELLIGENTPOINTER_CTHING_BINARY
#define FABLE_RETAIL_CPERSISTTRAITS_SCALAR_BINARYIN_SPEED_COPIES
#define FABLE_RETAIL_CPERSISTTRAITS_COPINIONDEED_BINARY
#define FABLE_RETAIL_CPERSISTTRAITS_PAIR
#define FABLE_RETAIL_CPERSISTTRAITS_PAIR_BINARY
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#include "fable_string.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/CWorld.h"
#include "engine/COpinionDeed.h"
#include "engine/CPersistTraits.h"
class CThing;
class CDataOutputStream;
template void CPersistTraits<CIntelligentPointer<CThing> >::TransferBinaryOut(CDataOutputStream &, CIntelligentPointer<CThing> &);
