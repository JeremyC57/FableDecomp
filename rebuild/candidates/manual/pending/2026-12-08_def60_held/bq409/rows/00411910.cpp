// CArray<char>::CArray(unsigned int n) -- the zero-filled size constructor: allocate n chars and zero them
// Leaf: ??0?$CArray@D@@QAE@I@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00411910, 77 bytes, thiscall, `ret 4`.
// Identity (DEF60 bq409): FableWin.pdb ??0?$CArray@D@@QAE@I@Z (0x0188ADB0; one PDB name set: Ego_r and Ego_d carry no such symbol). It
//   also lists the separate ??0?$vector@DV?$allocator@D@std@@@std@@QAE@I@Z (0x0188E700), retail 0x00410F30, byte-identical: two
//   COMDATs, two names (as the CArray<unsigned char> 0x00514E20 / vector<unsigned char> 0x005136B0 pair). Retail's six callers of this
//   address are CUserProfileManager::VerifySignature 0x004098E7, CQuestManager::LoadGameState 0x004B63F7,
//   CDataInputStream::ReadPresizedString 0x009963F7, CBankFileManager::OpenRetailBank 0x009A8ABE, CConsole::RunScript 0x009EC8E1 and
//   CEngineWorldMap::LoadWaterData 0x00B41FD0; each one's FableWin twin calls CArray<char>(n) 0x0188ADB0 (and none calls vector<char>(n)
//   0x0188E700). Was the vector<char>(n) self (the spelling of 0x00410F30).
// Callees: malloc 0x00BFEA0E (STLport allocator<char>::allocate, skipped for n == 0).
// Shape: engine/CArray.h's one-argument constructor forwards to STLport's vector(n) (FABLE_RETAIL_CARRAY; with the plain-char fill_n overload
//   FABLE_RETAIL_STLP_FILL_CHAR, else the generic loop keeps vector(n) out of line, a 19-byte wrapper): _Vector_base(n, a) zeroes
//   the three words, allocates, sets _M_end_of_storage = start + n; then _M_finish = uninitialized_fill_n(start, n, 0), a memset
//   (inlined /Oi as rep stosd + rep stosb). Emitted through an explicit instantiation of the constructor (the 0x00514E20 form).
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_FILL_CHAR   // STLport 4.6 _algobase.h plain-char fill / fill_n (memset): vector<char>(n) expands into the constructor as retail does
#include "engine/CArray.h"

template CArray<char>::CArray(unsigned int n);
