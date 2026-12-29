// CSoundResource's deleting destructor
// Leaf: ??_GCSoundResource@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2AAB0, 30 bytes. Nothing in Fable.exe refers to it.
// Identity: descriptive, libpk has no PDB or RTTI. Calls the destructor 0x00C37930. The compiler writes it for the `delete sound` of ReleaseSound 0x00C2A600,
//   which it expands in place there: this row takes in that row's file and has no code of its own.
#include "../src/compiled/00/c2/CEngineResourceManager_Render_00c2a600.cpp"
