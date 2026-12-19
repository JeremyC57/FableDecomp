// Leaf: ?GetSafeSectorSize@CAFile@@SIJXZ
// CAFile::GetSafeSectorSize() -- the sector size a bank file aligns its blocks to: a constant 2048.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00997B30, 6 bytes: `mov eax,800h ; ret`.
// Name (CX1, link-first group 1): Ego_r.pdb 0x00AFF5D0 + FableWin.pdb 0x02FEF780 ?GetSafeSectorSize@CAFile@@SIJXZ; the retail run
//   ConvertDirectoryAndFilenameToPath 0x009979E0, this row, the NFile::GetItemFromPath overload, GetCopyFilename 0x00997BB0 is the Ego_r
//   run 0x00AFF480, 0x00AFF5D0, 0x00AFF5E0, 0x00AFF630. The one caller, CWorldMap's WAD builder 0x00502170, passes the result to
//   CWADBank::OpenFileReadWrite as the block size.
#define FABLE_RETAIL_CAFILE_GETSAFESECTORSIZE
#include "fable_string.h"
#include "engine/CAFile.h"

long CAFile::GetSafeSectorSize()
{
    return 2048;
}
