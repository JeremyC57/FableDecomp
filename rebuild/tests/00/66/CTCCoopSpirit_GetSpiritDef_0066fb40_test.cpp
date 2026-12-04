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
typedef const CCoopSpiritDef& (CTCCoopSpirit::*AccessMethod)() const;
struct Tag { typedef AccessMethod type; friend AccessMethod getAccessor(Tag); };
template<class T,typename T::type Method> struct Expose {
    friend typename T::type getAccessor(T) { return Method; }
};
template struct Expose<Tag,&CTCCoopSpirit::GetSpiritDef>;

int main()
{
    ComponentImage image; DefinitionImage defs[3];memset(&image,0xcd,sizeof(image));
    const CTCCoopSpirit& c=*reinterpret_cast<const CTCCoopSpirit*>(&image);
    for(unsigned i=0;i<3;++i) {
        const CCoopSpiritDef* expected=reinterpret_cast<CCoopSpiritDef*>(&defs[i]);
        memcpy(image.bytes+40,&expected,sizeof(expected));
        if(&(c.*getAccessor(Tag()))()!=expected)return 1;
    }
    puts("PASS field-0x28 getter 0x0066FB40");
    return 0;
}