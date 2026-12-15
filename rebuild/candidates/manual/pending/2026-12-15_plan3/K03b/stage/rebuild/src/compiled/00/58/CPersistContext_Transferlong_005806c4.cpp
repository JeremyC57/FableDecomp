// Leaf: ??$Transfer@W4EHeroTrainingStatus@@@CPersistContext@@QAEXPBDAAW4EHeroTrainingStatus@@@Z
#pragma optimize("s",on)
// CPersistContext::Transfer<EHeroTrainingStatus>(const char* name, EHeroTrainingStatus& value) -- the two-argument overload: transfer with
// the type's default value, forwarding to the three-argument instance 0x00580371.
// Retail 0x005806c4: a thiscall member (this in ecx, passed through unspilled), 2 stack args, ret 8; it zeroes a local temporary (the
// default) and calls 0x00580371 with (name, value, temporary).
// Identity (PLAN3 K03b, n14 Q5-6): Ego_r.pdb ??$Transfer@W4EHeroTrainingStatus@@@CPersistContext@@QAEXPBDAAW4EHeroTrainingStatus@@@Z
// (engine/EHeroTrainingStatus.h names this address too); its callee is the EHeroTrainingStatus instance of the three-argument template
// (retail RTTI of the wrapper vtable 0x0124F2F4 that 0x00580371 stores). The body is the shared header's: the two-argument template
// `Transfer(name, value, GetDefaultVal<T>())` (FABLE_RETAIL_CPERSISTCONTEXT_NAMED_DEFAULTS) and the protected static
// ??$GetDefaultVal@W4EHeroTrainingStatus@@@CPersistContext@@KI?AW4EHeroTrainingStatus@@XZ (Ego_r.pdb), inline: a CPersistTraits<T> local's
// zero DefaultVal (FABLE_RETAIL_CPERSISTCONTEXT_GETDEFAULTVAL_BODY + FABLE_RETAIL_CPERSISTTRAITS).
// Was ?Transfer_long_@CPersistContext@@QAEXPADPAJ@Z on a row-local model calling an extern "C" PersistHelper_580371 stand-in.
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTCONTEXT_NAMED_DEFAULTS
#define FABLE_RETAIL_CPERSISTCONTEXT_GETDEFAULTVAL_BODY
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#include "engine/CPersistContext.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
#include "engine/EHeroTrainingStatus.h"

template void CPersistContext::Transfer<EHeroTrainingStatus>(const char* name, EHeroTrainingStatus& value);
