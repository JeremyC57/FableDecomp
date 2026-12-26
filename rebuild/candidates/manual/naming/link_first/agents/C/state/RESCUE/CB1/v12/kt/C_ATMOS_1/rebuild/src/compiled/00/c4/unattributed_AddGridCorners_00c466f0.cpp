// CRegionCollector::Visit(const CGridCoordinate& cell) -- intern the four corners of a scaled grid coordinate, the first one as visited
// Leaf: ?Visit@CRegionCollector@@UAEXABUCGridCoordinate@@@Z
// Naming (kit C_PKLISTS_3, 2026-12-25): the self was ?AddGridCorners@CGridCornerAccumulator@@QAEXPBUCGridCoordinate@@@Z. Descriptive: it is slot 0 of 0x012B7D64, the table that the
//   constructor of the region map 0x00C467D0 gives its collector; the field at +4 is the map's node list (libpk/CRegionMap.h).
// Retail 0x00C466F0, 218 bytes. Propagated CWorld event-handler label is contradicted by every callee.
// 00C620B0 converts two integer coordinates to float; 00C46F20 scales a vector;
// 00C46E70 adds vectors; 00C465F0 interns a vector+length and marks the first corner.
// Field +8 is the grid step.
// Eight-byte stack alignment and all six vector slots at eight-byte boundaries establish vector alignment.
#include "libpk/CRegionMap.h"
struct __declspec(align(8)) CGridVector : C2DVector {
    CGridVector() {}
    CGridVector(float x, float y) : C2DVector(x, y) {}
};
struct CGridCoordinate { long X, Y; CGridVector ToVector() const; }; // 0x00C620B0
CGridVector* __fastcall ScaleGridVector(CGridVector*, const CGridVector*, float); // 0x00C46F20
CGridVector* __fastcall AddGridVector(CGridVector*, const CGridVector*, const CGridVector*); // 0x00C46E70
void CRegionCollector::Visit(const CGridCoordinate& coordinate)
{
    CGridVector base;
    {
        CGridVector converted = coordinate.ToVector();
        CGridVector value = converted;
        ScaleGridVector(&base, &value, m_cellSize);
    }
    CGridVector north;
    {
        CGridVector value(0, m_cellSize);
        AddGridVector(&north, &base, &value);
    }
    CGridVector east;
    {
        CGridVector value(m_cellSize, 0);
        AddGridVector(&east, &base, &value);
    }
    CGridVector northeast;
    {
        CGridVector value(m_cellSize, m_cellSize);
        AddGridVector(&northeast, &base, &value);
    }
    MarkRegion(base, 1);
    MarkRegion(north, 0);
    MarkRegion(east, 0);
    MarkRegion(northeast, 0);
}