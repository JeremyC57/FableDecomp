// Header port (HP7, 2026-11-29; item 2, gen_port.py): the row's local model `C_009c32b0` replaced by the shared header
//   engine/CFileInstaller.h (declaration line 146); defined on the real class in
//   the Ego_r.pdb / FableWin.pdb spelling. Was ?M@C_009c32b0@@QAEEXZ. Fields by offset: f -> Completed.
#include "engine/CFileInstaller.h"
// Leaf: ?IsComplete@CFileInstaller@@QBE_NXZ
bool CFileInstaller::IsComplete() const
{ return this->Completed; }