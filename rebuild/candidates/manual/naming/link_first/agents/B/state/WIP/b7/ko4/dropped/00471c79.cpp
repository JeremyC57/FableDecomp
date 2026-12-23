#pragma optimize("s",on)
// Leaf: Alloc
// Reconstruction of Alloc @ 0x00471c79: malloc a 0x20-byte list node and copy-construct the COpinionTransientOffset at +8.
// The function is _M_create_node of list<COpinionTransientOffset>. It keeps its stand-in name: under the real one it would clash with the differing copies in
//   0x00682810 and 0x00684610, whose units expand the copy constructor.
#include <new>
extern "C" void* __cdecl malloc(unsigned int size);   // MSVCR71 import thunk 0x00BFEA0E
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO
#define FABLE_RETAIL_COPINIONTRANSIENTOFFSET_COPY
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_DEEDS
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_SERIALISE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CTCCreatureOpinionOfHero.h"

class CScriptDataBase;

CScriptDataBase* __stdcall Alloc(long a) {
    void* base = malloc(0x20);
    COpinionTransientOffset* p = (COpinionTransientOffset*)((char*)base + 8);
    if (p) {
        new (p) COpinionTransientOffset(*(const COpinionTransientOffset*)a);   // 0x00471C9A
    }
    return (CScriptDataBase*)base;
}
