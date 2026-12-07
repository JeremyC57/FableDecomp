// CDiskFileWin32::GetPosition @ 0x0099ABD0.
// Leaf: ?GetPosition@CDiskFileWin32@@UBEJXZ
//
// Queries the current Win32 file pointer (via SetFilePointer with a zero move
// and FILE_CURRENT) but discards the API result, returning the cached logical
// position stored at this+0x08.
//
// Port + respell (agents BEH54 / BEH55, 2026-12-07; R54-2): was the made-up free `@GetPosition_0099abd0@4` (__fastcall) calling
//   SetFilePointer through a made-up IAT pointer global `_CDiskFileWin32_SetFilePointerIAT_0099abd0`. Now the member on
//   engine/CDiskFileWin32.h: Ego_r.pdb 0x00B04580 / FableWin.pdb 0x02FEDFD0 ?GetPosition@CDiskFileWin32@@UBEJXZ, the out-of-line virtual
//   of slot 7 of the vtable 0x0122D06C (its only reference in the image). The header declares it out of line for every includer and holds
//   the body under FABLE_RETAIL_CDISKFILEWIN32_GETPOSITION_BODY, which only this row defines: kernel32 SetFilePointer through the bound
//   import __imp__SetFilePointer@16 (0x0143FDE8), as the sibling SetPosition 0x0099ABF0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CDISKFILEWIN32_GETPOSITION_BODY
#include "fable_string.h"
#include "engine/CDiskFileWin32.h"
