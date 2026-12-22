#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "stlport/fable_containers.h"
class CHeroAbilityDef;
template <class T> class CDefPointer;
typedef CDefPointer<const CHeroAbilityDef>* CIterator;
// Leaf: ?OnReadFinished@@YIXPAUAutoTinyActiveFile@@@Z
struct AutoTinyActiveFile
{
    void* resource;
    void* reader;
};
void __fastcall OnReadFinished(AutoTinyActiveFile* self)
{
    char status;
    std::__destroy_aux((CIterator)self->resource, (CIterator)self->reader, *(const std::__false_type*)&status);   // 0x005F939F
    if (self->resource != 0)
        free(self->resource);
}