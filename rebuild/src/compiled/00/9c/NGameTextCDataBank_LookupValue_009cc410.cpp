// CBankFile::FindIndexBySymbolCRC(unsigned long crc) const -- the entry index mapped to a symbol CRC in the bank's sorted CRC -> index vector map (SymbolCRCIndices +0xd0); 0 when absent
// Leaf: ?FindIndexBySymbolCRC@CBankFile@@QBEKK@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009CC410, length 64 bytes, ret 4.
// Callees: CVectorMap<unsigned long, unsigned long>::LowerBound(const unsigned long&) const @ 0x009D20D0 (out of line; its landed self is the
//   PDB const ?LowerBound@?$CVectorMap@KKV?$CKeyPairCompareLess@KK@@@@QBEPBU?$pair@KK@std@@ABK@Z).
// Shape: the header's const CVectorMap::Find (`i == end() || key < i->first ? end() : i`) expanded, the key bound by reference (its slot address
//   is what LowerBound receives), the end pointer re-read by the caller's `it == end()` test; the mapped value (+4) is returned.
// NF556 (2026-11-30): identity and port. Was NGameText::CDataBank::LookupValue on a row-local key/entry map view (no PDB holds that name).
//   The PDB name is Ego_r.pdb / FableWin.pdb ?FindIndexBySymbolCRC@CBankFile@@QBEKK@Z, the spelling the landed caller 0x00595CC1
//   (CFrontEndManager::ConstructFileDescription) binds to 0x009CC410; engine/CBankFile.h (FABLE_RETAIL_CBANKFILE_FINDINDEXBYSYMBOLCRC) declares
//   it out of line at 0x009CC410 and places the CRC map (CVectorMap<unsigned long, unsigned long> SymbolCRCIndices) at +0xD0, the map this
//   body searches; the callee 0x009D20D0's landed self is that map's const LowerBound.
#define FABLE_RETAIL_BANKFILE_INDEX_UPDATE_PASS26
#define FABLE_RETAIL_CBANKFILE_FINDINDEXBYSYMBOLCRC
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#include "engine/CVectorMap.h"
#include "engine/CBankFile.h"

unsigned long CBankFile::FindIndexBySymbolCRC(unsigned long crc) const
{
    CVectorMap<unsigned long, unsigned long>::const_iterator it = SymbolCRCIndices.Find(crc);
    if (it != SymbolCRCIndices.end())
        return it->second;
    return 0;
}
