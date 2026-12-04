// Leaf: ?FrameUpdate@CTCCoopSpirit@@UAEXXZ
#define FABLE_RETAIL_CTCCOOPSPIRIT_DEF
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCCOOPSPIRIT_INTERFACE
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CThingPhysical.h"
#include "engine/CTCCoopSpirit.h"


#include <stdio.h>
#include <string.h>
#include <stdlib.h>
union SpiritImage { double align; unsigned char bytes[sizeof(CTCCoopSpirit)]; };
union ThingImage { double align; unsigned char bytes[sizeof(CThingPhysical)]; };
union DefinitionImage { double align; unsigned char bytes[sizeof(CCoopSpiritDef)]; };
static SpiritImage spirit;
static ThingImage parentImage, emitterImage;
static DefinitionImage definition;
static CBaseObject* emitter;
static CThing* parent;
static unsigned sequence, lookups;
static long stringIndex;
static char textToken;
static void step(const CTCCoopSpirit* receiver,unsigned digit) {
    if(receiver!=reinterpret_cast<const CTCCoopSpirit*>(&spirit))abort();
    sequence=sequence*10+digit;
}
CWideString::CWideString() {}
CWideString::~CWideString() {}
CDefStringTable GDefStringTable;
CCharString::CCharString(const char*,long) { PStringData=reinterpret_cast<CCharStringData*>(&textToken); }
CCharString::CCharString(const CCharString& other) { PStringData=other.PStringData; }
CCharString::~CCharString() {}
CBaseObject* CBaseIntelligentPointer::GetPItem() const {
    ++lookups;
    if(reinterpret_cast<const unsigned char*>(this)!=spirit.bytes+44)abort();
    return emitter;
}
CCharString CDefStringTable::GetString(long index) const {
    if(this!=&GDefStringTable || index!=stringIndex)abort();
    return CCharString("frame-particle",-1);
}
void CTCCoopSpirit::SetAppearanceParticle(const CCharString& value) {
    if (*reinterpret_cast<void* const*>(&value)!=&textToken)abort(); step(this,1);
}
void CTCCoopSpirit::UpdateMovement(){step(this,2);}
void CTCCoopSpirit::UpdateLocalJostling(){step(this,3);}
void CTCCoopSpirit::UpdateHeightAboveGround(){step(this,4);}
void CThing::Kill(bool force) {
    if(this!=parent || !force)abort(); sequence=sequence*10+5;
}
void CTCCoopSpirit::UpdateScore(){step(this,6);}
int main() {
    CCoopSpiritDef* def=reinterpret_cast<CCoopSpiritDef*>(&definition);
    memcpy(spirit.bytes+40,&def,sizeof(def));
    const float health[]={-2.5f,0.0f,17.0f};
    for(unsigned kind=0;kind<3;++kind) {
        emitter=kind?reinterpret_cast<CBaseObject*>(&emitterImage):0;
        emitterImage.bytes[0x91]=kind==2?1:0;
        for(unsigned h=0;h<4;++h) {
            parent=h?reinterpret_cast<CThing*>(&parentImage):0;
            memcpy(spirit.bytes+4,&parent,sizeof(parent));
            if(h)memcpy(parentImage.bytes+0xb4,&health[h-1],4);
            stringIndex=171+kind*19+h;
            memcpy(definition.bytes+48,&stringIndex,4);
            sequence=lookups=0;
            reinterpret_cast<CTCCoopSpirit*>(&spirit)->CTCCoopSpirit::FrameUpdate();
            unsigned expected=kind==1?234:1234;
            if(h==1 || h==2)expected=expected*10+5;
            if(sequence!=expected*10+6 || lookups!=(kind?2:1))return 1;
        }
    }
    puts("00670a10_TEST PASS");
    return 0;
}