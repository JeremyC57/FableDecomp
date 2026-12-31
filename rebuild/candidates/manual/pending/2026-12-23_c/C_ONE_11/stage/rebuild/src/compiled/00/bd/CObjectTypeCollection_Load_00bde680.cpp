// CObjectTypeCollection::Load(CMemoryDataInputStream& stream, const vector<CLocalDetailObjectCollectionType*>& types) -- read the render-update flag, the collection type index (resolved through the type table) and the primitive count, then create, load and link each primitive; false on a missing type or a failed primitive
// Leaf: ?Load@CObjectTypeCollection@CLocalDetailCacheMap@@QAE_NAAVCDataInputStream@@ABVCObjectTypeCollectionPalette@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BDE680, length 480 bytes (463 + int3 padding), `ret 8`.
// Callees: CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0, CObjectTypeCollection::CreatePrimitiveOfType 0x00BDE600;
//   primitive virtuals: slot 8 (+0x20) Load(stream), slot 5 (+0x14) post-load init, slot 0 scalar deleting destructor.
// Layout (retail): Type +0x04, Primitives list head +0x08 (each primitive links through its +0x04), the render-update
//   flag byte +0x14 (Ego_r.pdb places RenderUpdateNeeded at +0x18 after Map/SourceObjects; retail stores it at +0x14).
// Shape: the inlined CMemoryDataInputStream::Read of the landed CReactionMatch_MRPyramid::TransferBinaryIn 0x006FF810 (64-bit
//   position range check, chunk fast path, overflow reader); the flag/index/count reads share one long local homed in the
//   dead stream-argument slot, the per-primitive type id is a second local (homed in the dead `types` slot). The three
//   longs go through an inlined ReadLong() helper: only the helper's local escapes to the overflow reader, so the loop
//   count is not address-taken and its load schedules above the `primitive->Next = Primitives` link store as in retail.
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_SUBOBJECTS
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_LOADSTATICCONTENTS
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_OBJECTTYPECOLLECTION
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_OBJECTTYPECOLLECTION_LOAD_ONE
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_GETTYPEFROMINDEX_ONE
#include "engine/CDataInputStream.h"
enum LOCAL_DETAIL_PRIMITIVE_TYPE { LOCAL_DETAIL_PRIMITIVE_TYPE_MESH = 0, LOCAL_DETAIL_PRIMITIVE_TYPE_REPEATED_MESH = 1, LOCAL_DETAIL_PRIMITIVE_TYPE_HYBRID_MESH_ZSPRITE = 2, LOCAL_DETAIL_PRIMITIVE_TYPE_COUNT = 3 };   // Ego_r.pdb, FableWin.pdb and Ego_d.pdb
#include "engine/CLocalDetailCacheMap.h"
class CLocalDetailPrimitiveBase { public:
    virtual ~CLocalDetailPrimitiveBase();                           // slot 0
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void OnLoaded();                                        // slot 5 (+0x14)
    virtual void v06();
    virtual void v07();
    virtual bool Load(CDataInputStream& stream);                    // slot 8 (+0x20)
    CLocalDetailPrimitiveBase* Next;                                // +0x04
};

bool CLocalDetailCacheMap::CObjectTypeCollection::Load(CDataInputStream& stream, const CObjectTypeCollectionPalette& palette)
{
    long value = stream.ReadSLONG();
    RenderUpdateNeeded = value != 0;
    value = stream.ReadSLONG();
    Type = const_cast<CLocalDetailObjectCollectionType*>(palette.GetTypeFromIndex(value));
    value = stream.ReadSLONG();
    if (Type == 0)
        return false;
    for (long i = 0; i < value; ++i) {
        long primitiveType;
        stream.Read(&primitiveType, sizeof(primitiveType));
        CLocalDetailPrimitiveBase* primitive = CreatePrimitiveOfType((LOCAL_DETAIL_PRIMITIVE_TYPE)primitiveType);
        if (primitive == 0)
            return false;
        if (!primitive->Load(stream)) {
            delete primitive;
            return false;
        }
        primitive->OnLoaded();
        primitive->Next = Primitives;
        Primitives = primitive;
    }
    return true;
}
