// CCRCSymbolMap::AddSymbolDirty(const CCharString& name, long value) -- append (CRC(name), value) to the CRC->value map unsorted and mark it dirty; with duplicate checking on, first record the CRC in the used-names set
// Grade: RELOCATION_MATCH -- on the shared headers (engine/CCRCSymbolMap.h FABLE_RETAIL_CRCSYMBOLMAP_ADDSYMBOL_PASS32, engine/CVectorMap.h
//   Insert(key, value) as a value_type temporary, stlport/fable_containers.h vector, stlport/fable_map.h set); the header's real
//   STLport _M_insert_overflow body gives the register forwarding the old same-TU stand-ins were fitted for.
// Leaf: ?AddSymbolDirty@CCRCSymbolMap@@QAEXABVCCharString@@J@Z
// Retail: Fable.exe @ 0x00A385A0, 195 bytes (+ int3 padding), thiscall `ret 8`. FableWin.pdb
//   ?AddSymbolDirty@CCRCSymbolMap@@QAEXABVCCharString@@J@Z.
// Callers: CCRCSymbolMap::ParseEnum 0x00A38670 (the landed source calls it "AddEnumValue").
// Callees: Calc 0x004014A0 (CRC-32, `__fastcall(seed, chars, length)`, through the inline CCharString::GetCRC, Ego_r
//   ?GetCRC@CCharString@@QBEKXZ), set<unsigned long>::insert = _Rb_tree::insert_unique 0x00514C10 (pair result through a hidden
//   pointer, discarded), vector<pair<unsigned long, long> >::_M_insert_overflow 0x009B61F0 (STLport protected member, __false_type:
//   STLport does not know pair<unsigned long, long> to be POD; the self's body copy-constructs element by element).
// Shape: the CRC is computed twice (once per use); the set key temporary is homed in the name slot; the inline
//   CVectorMap::Insert builds the pair in the frame and push_backs it (`_Construct` from the registers, the empty tag
//   homed in the name slot on the overflow path), then Dirty = true on both paths.

#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CRCSYMBOLMAP_ADDSYMBOL_PASS32
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CCRC.h"
#include "stlport/fable_containers.h"
#include "engine/CCRCSymbolMap.h"

void CCRCSymbolMap::AddSymbolDirty(const CCharString& name, long value)
{
    if (CheckForDuplicateSymbols)
        NamesUsed.insert(name.GetCRC());
    SLONGMap.Insert(name.GetCRC(), value);
}
