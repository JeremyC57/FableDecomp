// Leaf: ?CSoundAtmospheresDef_scalar_deleting_destructor@@YIPAXPAVCSoundAtmospheresDef@@HE@Z
// F49-5 (DEF50): the CDefPointeeBase vftable store and the ~CResource call are the inline ~CDefPointeeBase of engine/CDefPointeeBase.h
//   (??_7CDefPointeeBase@@6B@ 0x01230BA0, already bound by 0x0042D910; ??1CResource@@UAE@XZ 0x009FC550), in place of the made-up
//   ?g_vtbl@@3HB, whose only table line landing def49 sm deleted. The rest of the row-local model is unchanged. The /Os pragma follows
//   the include so the header's inline ??_GCDefPointeeBase keeps retail's /O2 body (0x0042D9A0).
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefPointeeBase.h"
#pragma optimize("s",on)
struct CMember { };
extern void __fastcall CMember_dtor_00414ea0(CMember* def);

class CSoundAtmospheresDef { public:
    int f0;
    int Parent;
    void* f8;
    char pad[0x28 - 0xc];
    CMember m28;
};

void* __fastcall CSoundAtmospheresDef_scalar_deleting_destructor(CSoundAtmospheresDef* def, int edx, unsigned char flags)
{
    CMember_dtor_00414ea0(&def->m28);
    reinterpret_cast<CDefPointeeBase*>(def)->CDefPointeeBase::~CDefPointeeBase();
    if (flags & 1)
        operator delete(def);
    return def;
}