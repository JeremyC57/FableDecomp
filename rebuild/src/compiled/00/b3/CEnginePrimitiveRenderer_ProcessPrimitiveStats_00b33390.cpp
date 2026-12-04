#define FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27
// Leaf: ?ProcessPrimitiveStats@CEnginePrimitiveRenderer@@QBEXABV?$map@KKU?$less@K@std@@V?$allocator@U?$pair@$$CBKK@std@@@2@@std@@W4EEnginePrimitiveStatIndex@@AAKAAV?$CArray@VCCharString@@@@@Z
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_PRIMITIVE_STAT_NAMES
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CARRAY_PUSHBACK
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER
#define FABLE_RETAIL_CENGINERESOURCEMANAGER
#define FABLE_RETAIL_CMESHDATABANK
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CBANKFILE
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_CBANKFILE_ENTRYSYMBOL
#define FABLE_RETAIL_CBANKFILE_PEEKENTRYUPDATEDATA
#define FABLE_RETAIL_CBANKFILEENTRYUPDATEDATA_RETAIL
#define FABLE_RETAIL_CBANKFILE_UPDATE_PASS27
#define FABLE_RETAIL_CGRAPHICDATABANK_BANKFILE
#include "fable_string.h"
#include "engine/EIndexBufferPool.h"
#include "engine/EVertexBufferPool.h"
#include "engine/EShaderBankNo.h"
#include "engine/EEnginePrimitiveStatIndex.h"
#include "engine/EGraphicBankNo.h"
#include "stlport/fable_map.h"
#include "engine/CArray.h"
#include "engine/CBankFileEntryUpdateData.h"
#include "engine/CGraphicDataBank.h"
#include "engine/C3DMeshInfo.h"
#include "engine/CEngineResourceManager.h"
#include "engine/NEngineInternal.h"
#include "engine/CEnginePrimitiveRenderer.h"

CCharString FABLE_FASTCALL GFByteSizeToCharString(unsigned long, long);
void CEnginePrimitiveRenderer::ProcessPrimitiveStats(const std::map<unsigned long, unsigned long>& src,
    EEnginePrimitiveStatIndex index, unsigned long& dest_sum, CArray<CCharString>& dest_names) const
{
    dest_sum = 0;
    dest_names.clear();
    for (std::map<unsigned long, unsigned long>::const_iterator stat_itr = src.begin(); stat_itr != src.end(); ++stat_itr) {
        unsigned long key = stat_itr->first;
        unsigned long value = stat_itr->second;
        switch (index) {
        case ENGINE_PRIM_STAT_VERTICES:
        case ENGINE_PRIM_STAT_TRIANGLES: {
            const C3DMeshInfo* mesh_info = reinterpret_cast<const C3DMeshInfo*>(key);
            CCharString name(mesh_info->GetName());
            dest_names.push_back(name);
            break;
        }
        case ENGINE_PRIM_STAT_TEXTURES: {
            CCharString name(NEngineInternal::GPResourceManager->PeekGraphicBank(MAIN_GRAPHIC_BANK_NO)->PeekEntryUpdateData(key)->GetFilename(0));
            name += " -> " + GFByteSizeToCharString(value, 2);
            dest_names.push_back(name);
            break;
        }
        }
        dest_sum += value;
    }
}
