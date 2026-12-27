// CGameDefinitionManager::~CGameDefinitionManager() -- release the four cached def pointers (+0xdc, +0xd8, +0xd4, +0xd0, in reverse declaration order), then run the CDefinitionManager base destructor (tail jump)
// Leaf: ??1CGameDefinitionManager@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00450BFF, length 115 bytes (a size-optimised TU: unaligned start, `and dword ptr [m],0`).
// Name: Ego_r.pdb 0x00454C5E, FableWin.pdb 0x01913CFF. The destructor is virtual: slot 0 of the class table 0x01232C24 is the deleting destructor 0x00450BE3.
// Callees: each def's virtual slot 1 (Destroy) when its count reaches zero, CDefinitionManager::~CDefinitionManager @ 0x009B02E0.
// Class: as in the unit of the constructor 0x0044C6C2. The function stores no class table, so the destructor is the compiler's own.
#include "../src/compiled/00/44/CGameDefinitionManager_CGameDefinitionManager_0044c6c2.cpp"
