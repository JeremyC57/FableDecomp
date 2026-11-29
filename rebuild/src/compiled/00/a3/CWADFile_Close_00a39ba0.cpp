// Leaf: ?Close@CWADFile@@UAEXXZ
// Header port (HP7, 2026-11-29; item 2, gen_port.py): the row's local model `C00a39ba0` replaced by the shared header
//   engine/CWADFile.h (declaration line 15, virtual, opt-in FABLE_RETAIL_CWADFILE); defined on the real class in
//   the Ego_r.pdb / FableWin.pdb spelling. Was ?M@C00a39ba0@@QAEXXZ. Fields by offset: f8 -> Index, fc -> FilePos.
#define FABLE_RETAIL_CWADFILE
#include "engine/CWADFile.h"
void CWADFile::Close()
{ this->Index = 0u; this->FilePos = 0u; }