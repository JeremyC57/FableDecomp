// CDefinitionManager::GetPDefClassInfo(unsigned long crc) -- the class-info record of a definition class by name CRC: Find in the
//   CVectorMap<unsigned long, CDefClassInfo> at +0x78 (DefClassInfo); end() -> 0, else the pair's value.
// Retail: Fable.exe (TLC, VC7.1) @ 0x009AD350, 54 bytes, `ret 4`; one call, to the non-const LowerBound 0x009B2230 (field +0x0F).
//   No retail caller calls it out of line (every E8 / E9 and dword scanned): 0x009AD580 GetPDefClassInfo(const CCharString&) and
//   0x009AFB90 expand it.
// Name (advisor kit r23, 2026-12-15): ?GetPDefClassInfo@CDefinitionManager@@IAEPAVCDefClassInfo@1@K@Z, a protected non-const member returning
//   a pointer to the nested CDefClassInfo: Ego_r.pdb 0x00B05540 and FableWin.pdb 0x03061D20 (two sets; Codex 2026-12-15 Q6). Ego_r orders it
//   after GetPDefClassInfo(const CCharString&) const 0x00B05200, as retail orders 0x009AD2E0 before 0x009AD350. Was the made-up
//   `CUnattributed_009ad350::FindMapValueAt78` on a local eight-byte-value map; LowerBound 0x009B2230 steps 0x18 (a 4-byte key plus the
//   20-byte CDefClassInfo, 0x009B2269), as the shared header's map is laid out.
// Text: Codex's 2026-12-15 answer q6 (pending/2026-12-15_codex_answers/q6/), read as text; on engine/CDefinitionManager.h (opt-ins as the
//   landed 0x009AD2E0, plus FABLE_RETAIL_CDEFINITIONMANAGER_CLASSINFO_QUERIES, which declares this overload).
// Leaf: ?GetPDefClassInfo@CDefinitionManager@@IAEPAVCDefClassInfo@1@K@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CDEFINITIONMANAGER_LOADBINARY_PASS29
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_CTOR_SETSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_ADDSYMBOLDIRTY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_POINTER_CTOR_ADOPT
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_INSTANTIATEDEF
#define FABLE_RETAIL_CDEFINITIONMANAGER_CLASSINFO_QUERIES
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETPDEFCLASSINFO_INLINE   // plan 3 kit o04: the header's inline body (this row's text), emitted pick-any
#include "fable_string.h"
#include "engine/CDefString.h"
#include "engine/CDefClassBase.h"
#include "engine/CVectorMap.h"
#include "engine/CDefinitionManager.h"
namespace {   // Fidelity: scaffolding, not retail (emits the inline member's COMDAT; never called). The member is protected, so a
              // derived helper takes its address (kit r16's free-function form cannot name it).
struct CGetPDefClassInfoAddress : CDefinitionManager {
    typedef CDefClassInfo* (CDefinitionManager::*Ptr)(unsigned long);
    static Ptr Get();
};
CGetPDefClassInfoAddress::Ptr CGetPDefClassInfoAddress::Get() { return &CGetPDefClassInfoAddress::GetPDefClassInfo; }
}
