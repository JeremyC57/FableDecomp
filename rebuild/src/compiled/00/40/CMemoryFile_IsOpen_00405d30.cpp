// Leaf: ?IsOpen@CMemoryFile@@UBE_NXZ
// Header port (HP7, 2026-11-29; item 2, gen_port.py): the row's local model `C_00405d30` replaced by the shared header
//   engine/CMemoryFile.h (declaration line 39, virtual, opt-in FABLE_RETAIL_CMEMORYFILE); defined on the real class in
//   the Ego_r.pdb / FableWin.pdb spelling. Was ?M@C_00405d30@@QAEEXZ. Fields by offset: f -> Opened.
#define FABLE_RETAIL_CMEMORYFILE
#include "engine/CMemoryFile.h"
bool CMemoryFile::IsOpen() const
{ return this->Opened; }