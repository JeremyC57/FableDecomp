// Leaf: ?SaveGameState@CWorldMap@@QAEXAAVCPersistContext@@@Z
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CPERSISTCONTEXT_CWORLDMAP_FRIEND
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CREGION
#define FABLE_RETAIL_CREGION_TRANSFERGAMESTATE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTCONTEXT_ISBINARY
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_READ_ISVALIDPOSITION
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CPERSISTTRAITS_SCALAR_BINARYIN_SPEED_COPIES
#define FABLE_RETAIL_CWORLDMAP_SAVEGAMESTATE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CMapInfo.h"
#include "engine/CRegion.h"
#include "engine/CWorldMap.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistContext.h"
#include "engine/CPersistTraits.h"
#include "engine/NProgressDisplay.h"

void CWorldMap::SaveGameState(CPersistContext& context)
{
    unsigned long count = Regions.size();
    if (context.IsBinary()) {
        {
            context.CheckCRC("");
            CPersistTraits<unsigned long> traits;
            switch (context.Mode) {
            case CPersistContext::MODE_LOAD_BINARY: traits.TransferBinaryIn(*context.PLoadStream, count); break;
            case CPersistContext::MODE_SAVE_BINARY: traits.TransferBinaryOut(*context.PSaveStream, count); break;
            }
        }
        for (unsigned long i = 1; i < count; ++i) {
            CCharString name(Regions[i].GetName());
            context.Transfer(name);
            Regions[i].TransferGameState(context);
            {
                CCharString text("");
                NProgressDisplay::DisplayProgress(text, -1.0f, false, false);
            }
        }
    } else {
        for (unsigned long i = 1; i < count; ++i) {
            context.WriteString("REGION \"" + Regions[i].GetName() + "\"\r\n");
            Regions[i].TransferGameState(context);
            {
                CCharString end("END_REGION\r\n\r\n");
                context.WriteString(end);
            }
            {
                CCharString text("");
                NProgressDisplay::DisplayProgress(text, -1.0f, false, false);
            }
        }
    }
}
