// CSoundMap::TransferBinaryOut(CDataOutputStream&) const -- write sound-key/range records then criteria-key/string-table records
// Leaf: ?TransferBinaryOut@CSoundMap@@QBEXAAVCDataOutputStream@@@Z
// Retail0047034B,195 bytes ending ret4 at0047040B, no trailing padding.
// Stream writes993EA0 ULONG/993EB0 SLONG, both4 bytes through virtual Write slot4.
// NF555 (2026-11-30; type-model port onto the engine header, NF531-2): Ego_r.pdb / FableWin.pdb
//   ?TransferBinaryOut@CSoundMap@@QBEXAAVCDataOutputStream@@@Z (public const), as engine/CSoundMap.h declares it; the row-local
//   CSoundMap / CSoundVectorMap / CDefString view and the CDataOutputStreamMethods stand-in become the header classes (the preamble of
//   the landed sibling TransferBinaryIn 0x0047042A): SoundMap +0x00 / CriteriaMap +0x10 (16-byte TLC CVectorMaps), the stream's
//   ?WriteULONG@CDataOutputStream@@QAEXK@Z 0x00993EA0 / ?WriteSLONG@CDataOutputStream@@QAEXJ@Z 0x00993EB0 (engine/CDataOutputStream.h),
//   and the criteria value written through CDefString::TransferBinaryOut (inline: WriteSLONG(TablePos)).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_TRANSFER
#define FABLE_RETAIL_CCREATUREDEF_TRANSFER       // engine/CDefString.h: the inline CDefString::TransferBinaryOut (WriteSLONG(TablePos))
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CSOUNDMAP
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_CARRAY_INDEX_ASSERT
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
#include "engine/CDataOutputStream.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CSoundMap.h"
#pragma optimize("s",on)                         // after the includes (F519-3)

void CSoundMap::TransferBinaryOut(CDataOutputStream& output) const
{
    output.WriteULONG(SoundMap.size());
    for (unsigned long i = 0; i < SoundMap.size(); ++i) {
        output.WriteULONG(SoundMap[i].first);
        output.WriteULONG(SoundMap[i].second.FirstSound);
        output.WriteULONG(SoundMap[i].second.LastSound);
    }
    output.WriteULONG(CriteriaMap.size());
    for (unsigned long j = 0; j < CriteriaMap.size(); ++j) {
        output.WriteULONG(CriteriaMap[j].first);
        CriteriaMap[j].second.TransferBinaryOut(output);
    }
}
