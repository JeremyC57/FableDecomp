#ifndef FABLE_LIBPK_CREGIONVISITORS_H
#define FABLE_LIBPK_CREGIONVISITORS_H
// The visitor that CRegionSnapshot's constructor 0x00C46400 runs over a region map (NE3, 2026-12-22, kit NE3_VIS_B). DESCRIPTIVE libpk models (no PDB, no RTTI), as the
// landed constructor and CRegionMap::ForEach 0x00C465B0 name them.
//   vtable 0x012B7D50  CRegionVisitor   slot 0 _purecall, slot 1 0x00C46520
//   vtable 0x012B7D58  CRegionCopier    slot 0 0x00C46360, slot 1 0x00C46500
#ifdef FABLE_RETAIL_C2DVECTORI_TOFLOAT
struct C2DVectorF;
#endif
struct C2DVectorI {
    long X;                                 // +0x00
    long Y;                                 // +0x04
    C2DVectorI() : X(0), Y(0) { }
#ifdef FABLE_RETAIL_C2DVECTORI_XY        // opt-in (row 0x00C46ED0)
    C2DVectorI(long x, long y) : X(x), Y(y) { }
#endif
#ifdef FABLE_RETAIL_C2DVECTORI_TOFLOAT   // opt-in (kit C_PKLISTS_3)
    C2DVectorF ToC2DVectorF();                                         // 0x00C620B0
#endif
};
struct SRegionEntry {
    long       m_visited;                   // +0x00
    C2DVectorI m_cell;                      // +0x04
};
class CRegionVisitor {
public:
    virtual void Visit(const SRegionEntry& entry) = 0;
    virtual ~CRegionVisitor() { }
};
class CRegionCopier : public CRegionVisitor {                    // 0x10 bytes
public:
    SRegionEntry* m_pDest;                  // +0x04
    long          m_index;                  // +0x08
    long          m_count;                  // +0x0c
    CRegionCopier(SRegionEntry* dest, long count) : m_pDest(dest), m_index(0), m_count(count) { }
    virtual void Visit(const SRegionEntry& entry);
};
#endif // FABLE_LIBPK_CREGIONVISITORS_H
