#ifndef FABLE_LIBPK_CREGIONMAP_H
#define FABLE_LIBPK_CREGIONMAP_H
// The map of the regions round a point, built on the stack by the grid cursor (0x00C37050, 0x00C36CF0) and copied into a CRegionSnapshot (0x3C bytes), with the
// collector that fills it. Descriptive names (libpk has no PDB or RTTI), as the landed rows of the functions have them.
// libpk/CGridCursorOwners.h models the same class as fifteen words for the rows that only pass it on; FABLE_RETAIL_CREGIONMAP_NODES takes this one there.
#ifndef FABLE_RETAIL_PKCTRREDBLACKTREE_MEMBERS
#define FABLE_RETAIL_PKCTRREDBLACKTREE_MEMBERS                  // PKCTRAllocator
#endif
#include "libpk/CRegionNodeList.h"

class CRegionMap {
public:
    CRegionMap(float radius, float cellSize);               // 0x00C467D0
    ~CRegionMap();                                          // 0x00C46860
    long GetCount() const;                                  // 0x00C465D0
    PKCTRAllocator m_allocator;                             // +0x00 (table 0x012B2F60)
    CRegionNodeList m_regions;                              // +0x04
    float m_cellSize;                                       // +0x34
    float m_radius;                                         // +0x38
};

struct CGridCoordinate;                                     // two integers, a cell of the grid (0x00C466F0)
class __declspec(novtable) CCellVisitor {                   // what CGridCircle calls for each cell; Fable.exe has no table of it
public:
    virtual void Visit(const CGridCoordinate& cell) = 0;
};
class CGridCircle {
public:
    CGridCircle(float radius, CCellVisitor* visitor);       // 0x00C46900: visits every cell within the radius
};
class CRegionCollector : public CCellVisitor {              // table 0x012B7D64
public:
    CRegionCollector(CRegionNodeList* regions, float cellSize) : m_pRegions(regions), m_cellSize(cellSize) { }
    virtual void Visit(const CGridCoordinate& cell);        // slot 0, 0x00C466F0: the four corners of the cell
    void MarkRegion(const C2DVector& corner, long visited); // 0x00C465F0
    CRegionNodeList* m_pRegions;                            // +0x04
    float m_cellSize;                                       // +0x08
};

#endif // FABLE_LIBPK_CREGIONMAP_H
