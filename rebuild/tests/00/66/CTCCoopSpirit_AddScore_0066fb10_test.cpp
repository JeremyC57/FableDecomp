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
    const long deltas[]={15,-37,0,250000,-9999};
    for(unsigned i=0;i<5;++i) {
        ComponentImage image,expected; memset(&image,0xaa+i,sizeof(image));
        long score=-41+i; memcpy(image.bytes+16,&score,4); expected=image;
        CTCCoopSpirit& component=*reinterpret_cast<CTCCoopSpirit*>(&image);
        component.AddScore(deltas[i]); score+=deltas[i];
        memcpy(expected.bytes+16,&score,4);
        if(memcmp(&expected,&image,sizeof(image)))return 1;
    }
    puts("PASS CTCCoopSpirit::AddExperience 0x0066FB10");
    return 0;
}