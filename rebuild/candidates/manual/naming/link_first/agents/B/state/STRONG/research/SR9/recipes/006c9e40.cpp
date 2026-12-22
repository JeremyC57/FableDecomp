// Leaf: ??$GFSerialiseVectorBinaryIn@U?$pair@JPAVCOpinionDeed@@@std@@@@YIXAAVCMemoryDataInputStream@@AAV?$vector@U?$pair@JPAVCOpinionDeed@@@std@@V?$allocator@U?$pair@JPAVCOpinionDeed@@@std@@@2@@std@@@Z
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
#define FABLE_RETAIL_CDATAINPUTSTREAM_READ3DVECTOR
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
void CPersistTraits<COpinionDeed*>::TransferBinaryOut(CDataOutputStream& os, COpinionDeed*& value)
{
    os.WriteSLONG(value->DeedType);
    os.WriteSLONG(value->DeedHandle);
    os.Write3DVector(value->Position);
    os.WriteSLONG(value->IsStillHappening ? CWorld::GetFrame() : value->FrameHappened);
    os.WriteEBOOL(value->IsCrimeReportedToVillage);
    os.WriteEBOOL(value->IsCrime);
    os.WriteSLONG(value->ExtraData);
    CPersistTraits<CIntelligentPointer<CThing> > pointer_traits;
    pointer_traits.TransferBinaryOut(os, reinterpret_cast<CIntelligentPointer<CThing>&>(value->PTarget));
}
void CPersistTraits<COpinionDeed*>::TransferBinaryIn(CMemoryDataInputStream& is, COpinionDeed*& value)
{
    value = new COpinionDeed(static_cast<EOpinionDeedType>(0), 0, C3DVector(0.0f, 0.0f, 0.0f), 0, false, false, 0);
    value->DeedType = static_cast<EOpinionDeedType>(is.ReadSLONG());
    value->DeedHandle = is.ReadSLONG();
    value->Position = is.Read3DVector();
    value->FrameHappened = is.ReadSLONG();
    value->IsStillHappening = false;
    value->IsCrimeReportedToVillage = is.ReadEBOOL();
    value->IsCrime = is.ReadEBOOL();
    value->ExtraData = is.ReadSLONG();
    CPersistTraits<CIntelligentPointer<CThing> > pointer_traits;
    pointer_traits.TransferBinaryIn(is, reinterpret_cast<CIntelligentPointer<CThing>&>(value->PTarget));
}
template void FABLE_FASTCALL GFSerialiseVectorBinaryOut<std::pair<long, COpinionDeed*> >(CDataOutputStream& os, std::vector<std::pair<long, COpinionDeed*> , std::allocator<std::pair<long, COpinionDeed*> > >& vec);
template void FABLE_FASTCALL GFSerialiseVectorBinaryIn<std::pair<long, COpinionDeed*> >(CMemoryDataInputStream& is, std::vector<std::pair<long, COpinionDeed*> , std::allocator<std::pair<long, COpinionDeed*> > >& vec);
