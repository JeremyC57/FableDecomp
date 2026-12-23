// CAFile::~CAFile() -- the compiler-generated destructor: the base ~CBaseClassNonCopyable (a forwarder)
// Leaf: ??1CAFile@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00401620, 5 bytes: `jmp 0x0099A300` (~CBaseClassNonCopyable), then int3 padding; no reference in the image (retail keeps
//   unreferenced bodies). Callers have it expanded: the deleting destructor 0x004192B0 (slot 0 of the class table 0x0122ECCC) calls 0x0099A300 itself.
// Identity: FableWin.pdb ??1CAFile@@UAE@XZ, main.obj proc 63, between SetErrorCallback / SetHardDiskErrorCallback / ~CDiskFileWin32 (54, 55, 60) and
//   CDiskFileWin32::GetLength (64); Ego_d.pdb has the same run in main.obj. Retail's run is 0x00401600 SetErrorCallback (stores 0x013BC9FC), 0x00401610
//   SetHardDiskErrorCallback (stores 0x013BCA00), 0x00401620, 0x00401630 ~CDiskFileWin32, 0x00401650 IsIOFinished, 0x00401660 GetAlignment.
// TU: Option S thin row of 0x00402510 GFMain (main.obj), whose unit destroys two CDiskFileWin32 by value: VC7.1 emits its pick-any copies of the two callback
//   setters, then ??1CAFile, then ??1CDiskFileWin32, in that order (the second witness of the placement). Included below with no code of its own.
// Flags: /Gr /GS
#include "../src/compiled/00/40/global_GFMain_00402510.cpp"
