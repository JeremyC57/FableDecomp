// CDefinitionManager::GetDefGlobalIndexFromName(const CCharString& name) const -- the global def index of a def name: through the name-CRC map when it is populated, otherwise by asking the definition symbol map; 0 for an empty name or an unknown one
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009AD410, length 141 bytes.
// Callees: Calc @ 0x004014A0 (`__fastcall(seed, chars, length)`, CRC-32 over the table at 0x0129A168),
// CVectorMap<unsigned long, long>::LowerBound(const unsigned long&) @ 0x009B21F0 (manifest names the CDefString
// instantiation; identical bodies), CSymbolMap::FindSymbol(const CCharString&, long&) const @ 0x009E5170 (manifest "SymbolMap_Lookup").
// Layout (Ego_r.pdb with retail 12-byte vectors): PDefinitionSymbolMap (CCountedPointer<CSymbolMap>: Object +0x60,
// Info +0x64), NameCRCToIndexMap (CVectorMap<unsigned long, long>: first +0x68, last +0x6c) -- modelled locally.
// Shape: the empty-name test is the two-step accessor (null block, then zero length) with duplicated `return 0` tails;
// the fallback's out-value `index` is declared at function scope, so it gets its own push-ecx frame word instead of
// sharing the dead `name` slot with the CRC key's conversion temporary. The map test is the inline empty(), and the
// lookup is the inline find(const unsigned long&): LowerBound, then `e = m_pLast` and the miss test that returns e.
// Calc and LowerBound are LTCG-compiled in retail, so the caller knows neither writes memory: the pre-CRC m_pLast load
// is reused for e (a `mov esi, ebp` copy after the call) and the compare keeps the key in edi rather than re-reading the
// temporary. Same-TU noinline stand-ins with the retail algorithms reproduce that knowledge. The final hit test
// re-reads end(). The symbol map is reached through CCountedPointer::operator->, which loads the object before the
// arguments are pushed.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   NF104 (q4973): Calc 0x004014A0 is CCRC::Calc (Ego_r.pdb ?Calc@CCRC@@SIKKPBXK@Z; engine/CCRC.h, the landed self row's spelling, bound by
//   192 landed rows); the table 0x0129A168 is the self row's g_CRCTable. Was the free stand-in Calc_004014a0(unsigned long, const char*,
//   unsigned long) over g_crcTable_0129a168.
//   NFB5 (2026-12-08): the table is respelt to its PDB name ?CRC32TAB@@3QBKB (Ego_r / FableWin / Ego_d: const unsigned long[256]); was g_CRCTable.
//   Fidelity: same-TU strong definition of 0x004014A0 (retail TU-mate)
//   Stand-in for LowerBound @ 0x009B21F0 (the retail binary search; same TU so the caller sees that it writes no memory).
//   wfr3 C21 (2026-12-02): the row-local CSymbolMap `Lookup(name, long*)` stand-in replaced by engine/CSymbolMap.h's HP18 declaration
//   of Ego_r.pdb / FableWin.pdb ?FindSymbol@CSymbolMap@@QBE_NABVCCharString@@AAJ@Z (0x009E5170; declaration only, beside the row-local
//   CCharString model).
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/005ac10e/respell/009ad410 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /O2 /Oy /W3
// CDefinitionManager first checks the CRC index and falls back to the loaded symbol map.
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
#define FABLE_RETAIL_CDEFINITIONMANAGER_SAVEBINARY_PASS23
#define FABLE_RETAIL_CDEFINITIONMANAGER_LOADBINARY_PASS29
#define FABLE_RETAIL_CCRC_ORIGINAL_TYPED_LOOP_PASS27
#define FABLE_RETAIL_CRC32TAB_PASS29
#define FABLE_RETAIL_CCHARSTRING_GETCHAR
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CSYMBOLMAP_FINDSYMBOL
#include "engine/CCRC.h"
#include "fable_string.h"
#include "engine/CDefString.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefinitionManager.h"

// Leaf: ?GetDefGlobalIndexFromName@CDefinitionManager@@QBEJABVCCharString@@@Z
long CDefinitionManager::GetDefGlobalIndexFromName(const CCharString& name) const
{
    long index;
    if (name.GetLength() == 0)
        return 0;
    if (!NameCRCToIndexMap.empty()) {
        long key = name.GetCRC();
        CVectorMap<unsigned long,long>::const_iterator it = NameCRCToIndexMap.Find(key);
        if (it != NameCRCToIndexMap.end())
            return it->second;
    } else if (PDefinitionSymbolMap->FindSymbol(name, index)) {
        return index;
    }
    return 0;
}
