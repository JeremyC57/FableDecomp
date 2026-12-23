// NAnimationEvents::CManager::LoadBinary(const CWideString& fileName) -- read the binary extra-event file into AnimToExtraEventsMap (animation id, event list)
// Leaf: ?LoadBinary@CManager@NAnimationEvents@@AAEXABVCWideString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006F9F90, 1109 bytes, `ret 4`. Name: Ego_r.pdb; the reader of the landed SaveBinary 0x006F92A0.
// Callees: CDiskFileWin32 0x0099AD80 / Read 0x0099A960, CMemoryDataInputStream::OpenMemorySource 0x00994570, CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0,
//   vector<pair<unsigned long, CSmallVector<CEvent,32> > >::resize 0x006FCF90, CSmallVector<CEvent,32>::resize 0x006FADE0.
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_CSMALLVECTOR_RESIZE_NOINLINE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#include "fable_string.h"
#include "engine/NAnimationEvents_CManager.h"
#include "engine/CDiskFileWin32.h"
#include "engine/CMemoryDataInputStream.h"
namespace NAnimationEvents {
void CManager::LoadBinary(const CWideString& fileName)
{
    CDiskFileWin32 file(fileName, FILE_ACCESS_READ, 2);
    CArray<unsigned char> buffer(file.GetLength());
    file.Read(buffer.GetAsCArray(), buffer.size(), 0);
    CMemoryDataInputStream stream;
    stream.OpenMemorySource(buffer.GetAsCArray(), buffer.size());
    long count = stream.ReadSLONG();
    AnimToExtraEventsMap.resize(count);
    for (long i = 0; i < count; ++i) {
        AnimToExtraEventsMap[i].first = stream.ReadULONG();
        CSmallVector<CEvent, 32>& events = AnimToExtraEventsMap[i].second;
        long eventCount = stream.ReadSLONG();
        events.resize(eventCount, CEvent());
        for (long j = 0; j < eventCount; ++j) {
            events[j].Index = stream.ReadULONG();
            events[j].ExternallyImported = stream.ReadEBOOL();
            events[j].StopEvent = stream.ReadEBOOL();
            events[j].Time = stream.ReadFloat();
        }
    }
}
}
