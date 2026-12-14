// CQuadHolder::Set2DPosition(float value) -- Change a stored parameter and return an integer changed flag.
// Identity: descriptive libpk names, no corresponding PDB name recovery claimed. Own caller00c20eb0 passes the float to field40; original parameter role not established. Manifest CGuiInputProcess::AddToInterface is wrong.
// Layout: no active shared header; untouched prefix40, own float field at40. Return is full-width0/1 as in retail.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c34580 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?Set2DPosition@CQuadHolder@@QAEHM@Z
// Flags: /O2 /Oy /W3
// Descriptive: libpk holder names use the event field and operation.
#include "rebuild_abi.h"
#define FABLE_RETAIL_LIBPK_TRACKED_POSITION_PASS33
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#include "libpk/CSoundPosition.h"
int CQuadHolder::Set2DPosition(float value) {
    if (m_pan == value) return 0;
    m_pan=value;
    return 1;
}
