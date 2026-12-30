// CBankFile::DeleteEntry(unsigned long index) -- forget an entry: reset its runtime record, delete its pending update data, clear the block order and bump the change count
// Leaf: ?DeleteEntry@CBankFile@@AAEXK@Z
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009CD3C0, length 184 bytes (+8 int3), ret 4.
// Callees: operator delete[] @ 0x00BFEB1C (the update's InfoBuffer), CSmallVector<CCharString,8>::Clear @ 0x009D2110,
// operator delete @ 0x00BFE9BC, memmove @ 0x00BFEAE6 (the inlined BlockOrder.clear()).
// Shape: `RuntimeData[index] = CRuntimeData()` -- CRuntimeData has a user ctor, so the temporary is built in the dead
// index-argument slot (two zero bytes, the third word copied from there); the update pointer's delete runs the inline
// destructor (InfoBuffer delete[] + zero, InfoSize = 0, Filenames cleared) and the slot is re-read for the zero store;
// BlockOrder.clear() is the erase(begin(), end()) copy-down helper of the landed vector resize 0x005697C0 (`cmp eax,eax`).
// Layout: the landed retail CBankFile model (0x009CC240): RuntimeData +0x20, UpdateData +0x2c, ChangeCount +0x90,
// BlockOrder +0xe0 (CArray<unsigned long>, PDB +0x100). Ego_r.pdb CBankFileEntryUpdateData: StateBlockCRC +0, InfoSize +4,
// InfoBuffer +8, Filenames +0xc, RequiresUpdate +0x14, Exists +0x15.
// Unit: DeleteEntry, CloseEntries and the private destructor ??1CBankFileEntryUpdateData@@AAE@XZ, which both expand, stand in lib_bank_file.cpp (FableWin.pdb), so the three
// functions are in one file, that of CloseEntries 0x009CD850, included below.
#include "../src/compiled/00/9c/CBankFile_InternalClose_009cd850.cpp"
