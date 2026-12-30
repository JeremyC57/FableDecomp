// PKCTRRedblackMap::Insert(const unsigned long* key, void* const* value) -- inserts a key/value pair: returns 2 when the key is already present, 1 when the node allocator is exhausted, else links a red node under the search parent, rebalances (InsertFixup) and clears the lookup cache, returning 0
// Leaf: ?Insert@PKCTRRedblackMap@@QAEJPBKPBQAX@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C1B720, 167 bytes (+ int3 padding), __fastcall `ret 8`.
// Identity: the libpk audio library's second red-black container (the landed InsertFixup 0x00C1B470 model: no vtable,
//   the node allocator +0, the nil sentinel +4, the root +0x1c, a last-found cache +0x20; node { left, right, parent,
//   colour, key +0x10 (unsigned compare), value +0x14 }); the file manager keeps its open files in one at +0x20
//   (0x00C1A070). No PDB name set holds a PKCTR symbol: the names are descriptive.
// Caller: the file manager's open @ 0x00C1A7B4. Callees: the allocator's virtual Allocate (slot 1, no arguments) and
//   InsertFixup @ 0x00C1B470 (landed).
// Shape: Niemann's insertNode: `parent = node` sits between the equality `je` and the ordering `jae`; the new node's
//   fields are stored parent, left, right, colour, key, value (the value pointer loaded first); the two error returns
//   keep their own epilogues ahead of the link-in path.
// Label correction: the catalog's `BTree_InsertNode` is descriptive.
// Unit: a thin row of PKCDefaultFileManager::OpenFile 0x00C1A510. That function gets the bytes of Fable.exe only when the compiler sees this body, so the
//   body stands there once and this row includes the file.
#include "../src/compiled/00/c1/PKCDefaultFileManager_OpenFile_00c1a510.cpp"
