// Leaf: ?GetAcceptedBoastsForScript@CQuestManager@@QBEXABVCCharString@@AAV?$list@VCBoast@CQuestManager@@V?$allocator@VCBoast@CQuestManager@@@std@@@std@@@Z
// CQuestManager::GetAcceptedBoastsForScript(const CCharString& scriptName, std::list<CBoast>& out) const -- refill `out` with copies of every accepted boast of this script (catalog label TransferBoastToUI is wrong)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004B1960, length 141 bytes (padded to 144), `ret 8`.
// Callees: list<CBoast>::clear() @ 0x004B8C00 (catalog label "CGuiControlTreePane::SortTreeRecursively" is propagated:
// the body destroys Title/Text/ScriptName of every node, frees it and re-links the head), Compare @ 0x00411570 (the
// inlined CCharString equality), malloc @ 0x00BFEA0E (0x28-byte node), CBoast::CBoast(const CBoast&) @ 0x004B73A0.
// Layout: AcceptedBoasts (list<CBoast>) at +0x6c; node {next, prev, CBoast +8} (0x28 bytes).
// Shape: the comparison is the inline CCharString::operator== (node string on the left); the name's string block is re-read from the argument every pass (malloc and the copy ctor may write memory);
// push_back is STLport's inline insert(end(), x): end() read before the malloc, placement new null-tested, then the four
// link stores; `this` is spilled to the push-ecx frame word because esi carries the new node.
// Option S unit (NF556, 2026-11-30; R496-1 / R505-4, NF547-1): this function's one body lives in its retail TU-mate's row 0x004B2890
//   (CQuestManager::PostBoastTransfer), which already defines it strong in the PDB spelling as a same-TU body (RELOCATION_MATCH at this
//   address, see that file's header). A standalone strong body here would be a second strong definition (NF530-6; the N1 unit link
//   showed it as NEWDUP 004b1960.obj v 004b2890.obj), so this row includes the owner with no code of its own. Before the unit this row
//   defined the CBoastList stand-in spelling ?GetAcceptedBoastsForScript@CQuestManager@@QBEXABVCCharString@@AAUCBoastList@@@Z.
#include "../src/compiled/00/4b/CQuestManager_PostBoastTransfer_004b2890.cpp"
