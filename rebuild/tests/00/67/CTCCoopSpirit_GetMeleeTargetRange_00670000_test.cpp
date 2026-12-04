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
    ComponentImage image; DefinitionImage def;memset(&image,0xcd,sizeof(image));
    const CTCCoopSpirit& c=*reinterpret_cast<const CTCCoopSpirit*>(&image);
    CCoopSpiritDef* p=reinterpret_cast<CCoopSpiritDef*>(&def);
    memcpy(image.bytes+40,&p,sizeof(p));
    const float range[]={-2.5f,0,10.125f,2500.f};
    for(unsigned i=0;i<4;++i) {memcpy(def.bytes+56,&range[i],4);if(c.GetMeleeTargetRange()!=range[i])return 1;}
    puts("CTCPhysicsBase_00670000_TEST PASS");
    return 0;
}