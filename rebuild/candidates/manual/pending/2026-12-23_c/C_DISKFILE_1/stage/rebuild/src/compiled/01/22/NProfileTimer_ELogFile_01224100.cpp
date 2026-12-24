// NProfileTimer::$E_LogFile() -- dynamic initializer of the profile timer's log file: an inline CDiskFileWin32 default constructor (base, empty pathname, vtable, not opened), then its destructor is registered with atexit
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01224100, 49 bytes, in `.text$yc`, reached from the .CRT$XCU table, plain `ret`.
// Identity (proven): Ego_r.pdb / FableWin.pdb `NProfileTimer::dynamic initializer for 'LogFile'` follows
//   `NProfileTimer::dynamic initializer for 'ProfilingInfo'`; retail's previous initializer 0x012240C0 builds the tree at
//   0x013CA86C and this one the object right after it at 0x013CA878 (0x86C + 0xC), whose vtable 0x0122D06C is CDiskFileWin32
//   (rtti-vtables.tsv). The registered thunk 0x0122A790 is the inline ~CDiskFileWin32 (vtable, Close 0x0099A920,
//   ~CWideString 0x0099B510, ~CBaseClassNonCopyable 0x0099A300), as the landed ~CDiskFileWin32 0x00401630.
// Label: the manifest's "sub_01224100" is a gap-scan placeholder.
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable() 0x0099A2F0, CWideString::CWideString() 0x0099AED0, _atexit 0x004012BC.
// Layout: engine/CDiskFileWin32.h, retail branch (Ego_r.pdb, 0x1c bytes).
// Shape: the landed CDiskFileWin32() 0x00415C30 inline: Opened is a body assignment after the pathname constructor.
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CDISKFILEWIN32_DEFAULTCTOR
#include "engine/CDiskFileWin32.h"

namespace NProfileTimer {
CDiskFileWin32 LogFile;                               // 0x013CA878
}
