// CSoundAtmospheresDef::Copy(const CDefClassBase* other) -- copy the base part and the vector of names at +0x28
// Leaf: ?Copy@CSoundAtmospheresDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E3FD0.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN   // 0x00432EE9 is called out of line
#include "stlport/fable_containers.h"
#include "engine/CDefClassBase.h"
class CSoundAtmospheresDef { public:
    unsigned char             pad[0x24];
    std::vector<CCharString>  Atmospheres;                             // +0x28 (after the table pointer)
    virtual void Copy(const CDefClassBase* other);
};

void CSoundAtmospheresDef::Copy(const CDefClassBase* other)
{
    *(CDefClassBase*)this = *other;
    Atmospheres = ((const CSoundAtmospheresDef*)other)->Atmospheres;
}
