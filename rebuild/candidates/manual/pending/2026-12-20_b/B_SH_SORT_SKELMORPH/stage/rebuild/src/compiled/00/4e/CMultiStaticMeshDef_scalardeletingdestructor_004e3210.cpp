// Leaf: ?CMultiStaticMeshDef_scalar_deleting_destructor@@YIPAXPAVCMultiStaticMeshDef@@HE@Z
// F49-5 (DEF50): the CDefPointeeBase vftable store and the ~CResource call are the inline ~CDefPointeeBase of engine/CDefPointeeBase.h
//   (??_7CDefPointeeBase@@6B@ 0x01230BA0, already bound by 0x0042D910; ??1CResource@@UAE@XZ 0x009FC550), in place of the made-up
//   ?g_vtbl@@3HB, whose only table line landing def49 sm deleted. The rest of the row-local model is unchanged. The /Os pragma follows
//   the include so the header's inline ??_GCDefPointeeBase keeps retail's /O2 body (0x0042D9A0).
// B_SH_SORT_SKELMORPH (2026-12-22): the member is std::vector<CMultiStaticMeshEntryDef>, so the call binds ~vector 0x004DFA66 by its name; the rest of the row-local model is unchanged. Bytes unchanged.
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefPointeeBase.h"
#define FABLE_RETAIL_CMULTISTATICMESHENTRYDEF
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "stlport/fable_containers.h"
#include "engine/CMultiStaticMeshEntryDef.h"
#pragma optimize("s",on)
typedef std::vector<CMultiStaticMeshEntryDef> CEntryVector;   // ~vector 0x004DFA66 (declared only)

class CMultiStaticMeshDef { public:
    int f0;
    int Parent;
    void* f8;
    char pad[0x28 - 0xc];
    unsigned char m28[0xc];   // CEntryVector (as bytes, so that the class keeps its trivial members)
};

void* __fastcall CMultiStaticMeshDef_scalar_deleting_destructor(CMultiStaticMeshDef* def, int edx, unsigned char flags)
{
    ((CEntryVector*)def->m28)->~CEntryVector();
    reinterpret_cast<CDefPointeeBase*>(def)->CDefPointeeBase::~CDefPointeeBase();
    if (flags & 1)
        operator delete(def);
    return def;
}