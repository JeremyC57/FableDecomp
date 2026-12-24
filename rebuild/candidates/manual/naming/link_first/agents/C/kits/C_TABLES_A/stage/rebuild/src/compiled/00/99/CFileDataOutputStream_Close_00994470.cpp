// CFileDataOutputStream::Close() -- nothing to do for a file stream.
// Leaf: ?Close@CFileDataOutputStream@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00994470, 1 byte (`ret`); slot 3 of the table 0x0129A6F8. Name: Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_FILE_DATA_OUTPUT_STREAM
#include "engine/CDataOutputStream.h"
#include "engine/CFileDataOutputStream.h"

void CFileDataOutputStream::Close()
{
}
