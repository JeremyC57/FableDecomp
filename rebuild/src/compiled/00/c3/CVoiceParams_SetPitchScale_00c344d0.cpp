// CQuadHolder::SetUserPitch(float value) -- Change a stored parameter and return an integer changed flag.
// Identity: descriptive libpk names, no corresponding PDB name recovery claimed. Own caller00c20c50 and neighboring GetPitch00c34410 multiply field56 with Pitch52. Manifest CGuiInputProcess::AddToInterface is wrong.
// Layout: no active shared header; untouched prefix56, own float field at56. Return is full-width0/1 as in retail.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c344d0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?SetUserPitch@CQuadHolder@@QAEHM@Z
// Flags: /O2 /Oy /W3
// Descriptive: libpk holder names use the event field and operation.
#include "rebuild_abi.h"
#define FABLE_RETAIL_LIBPK_TRACKED_POSITION_PASS33
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#include "libpk/CSoundPosition.h"
int CQuadHolder::SetUserPitch(float value) {
    if (m_userPitch == value) return 0;
    m_userPitch=value;
    return 1;
}
