//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c25ca0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??1CSampleRef@@QAE@XZ
// Flags: /O2 /Oy /W3
// Descriptive: 00C207F0 and the unwind of 00C21BA0 both destroy the sample member at +0x18.
#include "libpk/CSampleRef.h"
CSampleRef::~CSampleRef() {}
