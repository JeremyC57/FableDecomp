#pragma optimize("t", on)
// Leaf: ?CThingSwitch_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z
// wfr3 C01 (u25): the +0x4C member is the STLport std::map<CCharString, CCharString> (FableWin.pdb
//   ??1?$map@VCCharString@@V1@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@V1@@std@@@3@@std@@QAE@XZ, the landed
//   0x009AC310 self); its destructor is called out of line (FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY, declaration only), where a free
//   __fastcall stand-in AutoTinySecondMemberDestructor_009ac310 named it before. The +0x68 timer is engine/CTimer.h (~CTimer 0x00CD4470).
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "stlport/fable_map.h"
#define FABLE_RETAIL_NSCRIPT
#include "engine/CTimer.h"
typedef std::map<CCharString, CCharString> CStringToStringMap;
extern void __fastcall AutoTinyCompositeDestructor_00cbd510(void* self);
void* __fastcall CThingSwitch_CompositeScalarDeletingDestructor(void* self, int, unsigned int flags)
{
    ((CTimer*)(static_cast<unsigned char*>(self) + 104))->~CTimer();
    reinterpret_cast<CStringToStringMap*>(static_cast<unsigned char*>(self) + 76)->CStringToStringMap::~map();
    AutoTinyCompositeDestructor_00cbd510(self);
    if (flags & 1)
        operator delete(self);
    return self;
}
