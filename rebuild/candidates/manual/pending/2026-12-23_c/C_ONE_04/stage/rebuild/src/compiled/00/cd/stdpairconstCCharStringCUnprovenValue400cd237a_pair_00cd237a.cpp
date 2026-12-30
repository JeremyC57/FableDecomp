// std::pair<const CCharString, EScriptActiveStatus>::pair(const pair&) -- copy constructor: the first member through its out-of-line copy constructor, then the 4-byte second; returns this
// Leaf: ??0?$pair@$$CBVCCharString@@W4EScriptActiveStatus@@@std@@QAE@ABU01@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CD237A, 27 bytes, thiscall `ret 4`.
// Identity (descriptive): std::pair<const CCharString, EScriptActiveStatus>::pair(const pair&); evidence: descriptive value type: its callers are the node factory 0x00CD2C3A (0x00CD2C50, a 0x18-byte map node) and the `_Construct` helper 0x00CD2741; the node factory serves _M_insert 0x00CD2ECB <- insert_unique 0x00CD2F60 / 0x00CD3282 <- the landed map insert(hint) 0x00CD367C <- the landed operator[] 0x00CD39B1, used only by 0x00CBFAB8 on the global map at 0x0143E910 that CScriptManager::RegisterAllScripts fills with script name -> 4-byte value (0, or 0x33FFCC5B once). The landed rows call it map<CCharString, unsigned long>, but that operator[] is 0x0042D131 (CCodeSectionManager, PDB-typed) and retail has no identical-code folding, so this map's value type is a different 4-byte type; no PDB name pins it.
// Label: the manifest's "CComboMultiplierData" is propagated (family H044: six byte-identical bodies, each its own COMDAT; retail has
//   no identical-code folding, so each address is one record type).
// Callee: 0x0099EC30 (the first member's out-of-line copy).
// Shape: `first(o.first), second(o.second)` (or the matching assignments): edi holds the source, esi `this`, the 4-byte
//   second member is one eax move after the call.
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/EScriptActiveStatus.h"
#include "stlport/fable_map.h"

template std::pair<const CCharString, EScriptActiveStatus>::pair(const std::pair<const CCharString, EScriptActiveStatus>&);
