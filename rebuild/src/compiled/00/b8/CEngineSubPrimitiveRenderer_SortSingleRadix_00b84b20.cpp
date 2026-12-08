// CEngineSubPrimitiveRenderer::SortSingleRadix(const CSortElement* source, CSortElement* destination, unsigned long count, unsigned long radix) -- one stable 10-bit counting-sort pass of the radix sort: histogram digit `radix` of every key, prefix-sum the bucket offsets, then scatter the elements to destination in order
// Leaf: ?SortSingleRadix@CEngineSubPrimitiveRenderer@@AAEXPBVCSortElement@1@PAV21@KK@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B84B20, 232 bytes, __fastcall (this unused), `ret 10h`; `and esp,-8` frame with _chkstk
//   @ 0x00BFEA30 for the two 4 KB arrays.
// Identity: FableWin.pdb ?SortSingleRadix@CEngineSubPrimitiveRenderer@@AAEXPBVCSortElement@1@PAV21@KK@Z (0x02DB2AD0; one PDB name set,
//   Ego_r has no copy). No callers in retail: RadixSort 0x00B847D0 (landed) expands its three passes; this is the out-of-line copy.
//   The catalog's RadixSort_CountingPass_b84b20 and hand428's descriptive spelling are replaced by the PDB name.
// Statement order: FableWin's /Od body: memset(counts), the histogram loop with the digit in a named local, offsets[0] = 0 and the
//   prefix-sum loop from 1, the scatter loop with the digit local and `index = offsets[digit]++` before the element copy (each loop
//   its own `for` scope: Lionhead's for-scope macro shows as `xor ecx,ecx ; je` at /Od). Same spelling as the landed RadixSort.
// Layout: engine/CEngineSubPrimitiveRenderer.h retail branch (CSortElement {Key, Primitive}, 8 bytes) + nested opt-in
//   FABLE_RETAIL_CENGINESUBPRIMITIVERENDERER_SORTSINGLERADIX (the private declaration).
// Pick-any: none -- the object defines only the leaf (no COMDAT copies).
#define FABLE_RETAIL_CENGINESUBPRIMITIVERENDERER
#define FABLE_RETAIL_CENGINESUBPRIMITIVERENDERER_RADIXSORT
#define FABLE_RETAIL_CENGINESUBPRIMITIVERENDERER_SORTSINGLERADIX
#define FABLE_RETAIL_CARRAY_GETASCARRAY_START
#include "engine/CEngineSubPrimitiveRenderer.h"
#include <string.h>
void CEngineSubPrimitiveRenderer::SortSingleRadix(const CSortElement* source, CSortElement* destination, unsigned long count, unsigned long radix)
{
    unsigned long offsets[1024];
    unsigned long counts[1024];
    memset(counts, 0, sizeof(counts));
    for (unsigned long i = 0; i < count; ++i) {
        unsigned long value = (source[i].Key >> (radix * 10)) & 0x3ff;
        counts[value]++;
    }
    offsets[0] = 0;
    for (unsigned long j = 1; j < 1024; ++j)
        offsets[j] = offsets[j - 1] + counts[j - 1];
    for (unsigned long k = 0; k < count; ++k) {
        unsigned long value = (source[k].Key >> (radix * 10)) & 0x3ff;
        unsigned long index = offsets[value]++;
        destination[index] = source[k];
    }
}