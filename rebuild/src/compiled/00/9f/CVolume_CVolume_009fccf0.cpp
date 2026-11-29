// Reconstruction of CVolume::~CVolume (retail 0x009fccf0)
// Leaf: ??1CVolume@@UAE@XZ
// Pattern: set vtable, call a member cleanup helper with arg 1, tail-call base dtor.
// Header port (HP5, 2026-11-29; RHP4-4): the local CVolume model (CBaseClass base, the Uninitialise(bool) declaration) is replaced by
//   engine/CVolume.h (FABLE_RETAIL_CVOLUME: the Ego_r layout, Uninitialise 0x00A67460 ?Uninitialise@CVolume@@QAEX_N@Z). The destructor
//   is defined out of line here, as before (no FABLE_RETAIL_CVOLUME_DTOR_BODY).

#define FABLE_RETAIL_CVOLUME
#define FABLE_RETAIL_CVOLUME_LIFETIME
#include "engine/CVolume.h"

CVolume::~CVolume()
{
    Uninitialise(1);
}
