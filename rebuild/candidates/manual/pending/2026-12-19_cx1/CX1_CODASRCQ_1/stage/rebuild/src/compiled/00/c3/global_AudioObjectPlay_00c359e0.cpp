// _global::AudioObject_Play(CAudioObject* object, long a, long b, long c) -- libpk audio API: forwards three words to the object's bool member and returns its result as a BOOL
// Leaf: ?AudioObject_Play@@YGHPAUCAudioObject@@JJJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C359E0, 33 bytes, __stdcall `ret 0x10`. Descriptive name (no PDB covers
//   libpk): the catalog's `CExclusiveAssert_OnQuestItemUsed_Bool` is propagated. Caller: 0x00C49A36.
// Callee: the object's member @ 0x00C43EC0, CCodaSource::CreateQueue(unsigned int, callback, unsigned int) (GameCODA SDK name, engine/
//   CCodaSource.h opt-in FABLE_RETAIL_CCODASOURCE_QUEUE_API; CX1_CODASRCQ_1 respelt it from the stand-in ?Play@CAudioObject@@QAE_NJJJ@Z,
//   which no row defined). The object parameter keeps this row's landed type (its self spelling names it).
// Shape: `r ? 1 : 0` gives `neg al ; sbb eax,eax ; neg eax`.
#define FABLE_RETAIL_CCODASOURCE_QUEUE_API
#include "engine/CCodaSource.h"

struct CAudioObject;
typedef void (FABLE_STDCALL *TCodaQueueCallback)(void*, const _CQUEUEDESC*, unsigned int);

int __stdcall AudioObject_Play(CAudioObject* object, long a, long b, long c)
{
    return reinterpret_cast<CCodaSource*>(object)->CreateQueue((unsigned int)a, (TCodaQueueCallback)b, (unsigned int)c) ? 1 : 0;
}