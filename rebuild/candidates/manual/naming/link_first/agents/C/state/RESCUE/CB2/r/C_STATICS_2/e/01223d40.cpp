// `dynamic initializer for 'CAFile::DebugReadOnlyDrives'' (0x013BCA04) -- builds the empty STLport set (header node from malloc); registers the exit destructor 0x0122A4F0 with atexit
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01223D40, 60 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb have `dynamic initializer for 'CAFile::DebugReadOnlyDrives'' (lib_file_abstract.obj); second source: the function at 0x00999950 copies a set to it, as CAFile::SetDebugUseReadOnlyDrives(const std::set<char>*) of FableWin.pdb.
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CAFILE_DEBUGREADONLYDRIVES
#include "stlport/fable_map.h"
#include "engine/CAFile.h"

std::set<char> CAFile::DebugReadOnlyDrives;   // 0x013BCA04
