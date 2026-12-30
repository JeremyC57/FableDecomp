// CBankFile::InitEntry(unsigned long index, const CCharString& symbol, const CCharString& filename) -- index a new entry: by symbol (OpenFlags 0x40), by symbol CRC in the vector map (0x100), and by its lower-cased file name in the filename multimap (0x80, non-empty names only)
// Leaf: ?InitEntry@CBankFile@@AAEXKABVCCharString@@0@Z
// Grade: RELOCATION_MATCH -- the lower-cased filename as a named CCharString local in its own block (the
//   ConvertPathToFilename temporary dies right after GetAsLowerCase), then insert(make_pair(lower, index))
// Retail: Fable.exe (TLC, VC7.1) @ 0x009CE050, 302 bytes, thiscall, `ret 0Ch`. Callers 0x009CE6FD, 0x009CE892 (in CBankFile
//   code) and 0x009D026A.
// Identity: Ego_r.pdb `?InitEntry@CBankFile@@AAEXKABVCCharString@@0@Z` (the CBankFile member taking (unsigned long, const
//   CCharString&, const CCharString&)); the body fills exactly the PDB's SymbolIndices (+0xac retail), FilenameIndices
//   (+0xc4) and SymbolCRCIndices (+0xd0) under the OpenFlags (+0x78) bits. The manifest label "BankEntry_ProcessPath" is
//   descriptive.
// Callees: map<CCharString,unsigned long>::operator[] 0x0042D131, CCRC::Calc 0x004014A0,
//   vector<pair<unsigned long,unsigned long> >::_M_insert_overflow 0x009B6300, CBankFile::ConvertPathToFilename 0x009CBE10,
//   CCharString::GetAsLowerCase 0x0099ED10 / copy ctor 0x0099EC30 / dtor 0x0099EAE0, multimap insert_equal 0x009D34E0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CBANKFILE_FILENAMEINDICES
#define FABLE_RETAIL_CCHARSTRING_GETASLOWERCASE
#define FABLE_RETAIL_CBANKFILE_SYMBOLINDICES
#define FABLE_RETAIL_CBANKFILE_ADDENTRYMULTIPLEFILES
#define FABLE_RETAIL_BANKFILE_INDEX_UPDATE_PASS26
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "fable_string.h"
#include "engine/CCRC.h"
#include "engine/CBankFile.h"
void CBankFile::InitEntry(unsigned long index, const CCharString& symbol, const CCharString& filename)
{
    if (OpenFlags & 0x40)
        SymbolIndices[symbol] = index;
    if (OpenFlags & 0x100)
        SymbolCRCIndices.Insert(CCRC::Calc(0, symbol.GetAsCharArray(), symbol.GetLength()), index);
    if ((OpenFlags & 0x80) && !filename.IsEmpty())
    {
        CCharString lower = ConvertPathToFilename(filename).GetAsLowerCase();
        FilenameIndices.insert(std::make_pair(lower, index));
    }
}
