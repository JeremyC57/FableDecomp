#ifndef FABLE_LIBPK_COBJECTMAP_H
#define FABLE_LIBPK_COBJECTMAP_H
// The libpk map that finds a named entry by an object key. No PDB holds libpk names: class and method names are descriptive
// (rebuild/oracles/descriptive_names.tsv). The key is LHA::CET (both PDBs): 0x00C196A0 reads NumType +4, NumId +8, TextId +0xc
// and Bank +0x10, and LHA::CEngine::FindEvent 0x00C11AC0 passes its CET on. Owner at +4 from 0x00C19680.
namespace LHA { class CBank; class CET; }
class CNamedEntry;
class CNamedSet;
struct CObjectMapOwner;

class CObjectMap {
public:
    long m_0;
    CObjectMapOwner* m_pOwner;                     // +0x04
    CNamedSet* GetScope(LHA::CBank* bank);         // 0x00C19680
    CNamedEntry* Find(const LHA::CET& key);        // 0x00C196A0
};
#endif
