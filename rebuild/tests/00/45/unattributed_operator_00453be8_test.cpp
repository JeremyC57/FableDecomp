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

union DefinitionImage { double alignment; unsigned char bytes[sizeof(CCoopSpiritDef)]; };
static const CDefClassBase* from;
static CDefClassBase* to;
CDefClassBase& CDefClassBase::operator=(const CDefClassBase& rhs) {
    from=&rhs;
    to=this;
    return *this;
}
int main()
{
    for (unsigned i=0;i<17;++i) {
        DefinitionImage lhs,rhs,expected;
        memset(&lhs,0x4a+i,sizeof(lhs));
        for(unsigned j=0;j<sizeof(rhs);++j) rhs.bytes[j]=static_cast<unsigned char>(i+j*7);
        expected=lhs;
        memcpy(expected.bytes+40,rhs.bytes+40,20);
        CCoopSpiritDef& dest=*reinterpret_cast<CCoopSpiritDef*>(&lhs);
        const CCoopSpiritDef& source=*reinterpret_cast<const CCoopSpiritDef*>(&rhs);
        if (&(dest=source)!=&dest || from!=&source || to!=&dest) return 1;
        if (memcmp(&lhs,&expected,sizeof(lhs))) return 2;
        if (&(dest=dest)!=&dest || from!=&dest || to!=&dest || memcmp(&lhs,&expected,sizeof(lhs))) return 3;
    }
    puts("00453be8_TEST PASS");
    return 0;
}