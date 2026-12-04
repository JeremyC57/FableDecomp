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
static const char* observedText;
static long observedLength;
static unsigned calls;
CCharString::CCharString(const char* text, long length)
{
    PStringData=0;
    observedText=text;
    observedLength=length;
    ++calls;
}
CCharString::~CCharString() {}

int main()
{
    ComponentImage image;
    CCharString name=reinterpret_cast<const CTCCoopSpirit*>(&image)->CTCCoopSpirit::GetClassTypeName();
    if(calls!=1 || !observedText || strcmp(observedText,"CTCCoopSpirit") || observedLength!=-1)return 1;
    puts("00670b60_TEST PASS");
    return 0;
}