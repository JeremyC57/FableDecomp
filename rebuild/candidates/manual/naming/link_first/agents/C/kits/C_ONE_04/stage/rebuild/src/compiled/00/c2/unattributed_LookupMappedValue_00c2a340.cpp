// Leaf: ?FindTrack@CGridCursorWorld@@QAEPAUCSequenceTrack@@ABUCGridCellKey@@@Z
// CGridCursorWorld::FindTrack(const CGridCellKey& key) -- resolves a key pair through the attached resolver's slot-1 virtual, then looks the handle up in the embedded map object (slot 17) -- 0 when no resolver is attached or the owner is disabled
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C2A340, length 75 bytes. No direct callees
// (two virtual calls: slot 1 of the resolver at +0xd0, slot 17 (+0x44) of the embedded object at +0x68).
// The manifest label "CAIBrain::GetCurrentStateGroupType" is propagated (CAIBrain is 0xb0 bytes;
// this object reaches +0xd0) and is rejected; names are descriptive. The argument is a reference
// to a two-dword pair pushed right to left (second, first); the resolver's long result is a
// temporary whose address goes to the map lookup -- VC7.1 homes it in the dead by-reference
// argument slot ([esp+0Ch]), exactly as retail. The disabled flag at +0xcc is a byte.
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_AUDIO_GRID_CURSOR_PASS32
#define FABLE_RETAIL_AMBIENT_EVENT_PASS32
#define FABLE_RETAIL_CGRIDCURSORWORLD_KEYINDEX_ONE
#include "libpk/CGridCursorOwners.h"

CSequenceTrack* CGridCursorWorld::FindTrack(const CGridCellKey& key)
{
    if (Provider != 0 && !ProviderDisabled)
        return reinterpret_cast<CSequenceTrack*>(ByHandle.FindByKey(Provider->GetTrackId(key)));
    return 0;
}
