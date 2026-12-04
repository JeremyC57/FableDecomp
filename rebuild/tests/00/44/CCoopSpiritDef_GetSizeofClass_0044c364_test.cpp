#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCCOOPSPIRIT_INTERFACE
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#define FABLE_RETAIL_CTCCOOPSPIRIT_DEF
#define FABLE_RETAIL_CCOOPSPIRITDEF_DEFINE_STAT_NAME
#include "engine/CCoopSpiritDef.h"
#undef FABLE_RETAIL_CTCCOOPSPIRIT_DEF
#include "engine/CTCCoopSpirit.h"
#include <stdio.h>
#include <string.h>

union ComponentImage { double aligned; unsigned char bytes[sizeof(CTCCoopSpirit)]; };
union DefinitionImage { double aligned; unsigned char bytes[sizeof(CCoopSpiritDef)]; };

int main()
{
    DefinitionImage image; memset(&image,0xcf,sizeof(image));
    CCoopSpiritDef& def=*reinterpret_cast<CCoopSpiritDef*>(&image);
    if(def.CCoopSpiritDef::GetSizeofClass()!=sizeof(CCoopSpiritDef) || sizeof(CCoopSpiritDef)!=60)return 1;
    puts("CCoopSpiritDef_0044c364_TEST PASS");
    return 0;
}