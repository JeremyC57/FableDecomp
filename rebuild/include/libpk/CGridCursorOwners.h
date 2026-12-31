#ifndef FABLE_LIBPK_CGRIDCURSOROWNERS_H
#define FABLE_LIBPK_CGRIDCURSOROWNERS_H
#include "libpk/CGridCursor.h"

#ifdef FABLE_RETAIL_CREGIONMAP_NODES           // opt-in (kit C_PKLISTS_3, row 0x00C36CF0): the class with its members
#include "libpk/CRegionMap.h"
#else
class CRegionMap {
public:
    unsigned long Record[15];
    CRegionMap(float radius, float cellSize);
    ~CRegionMap();
};
#endif

struct CGridCellKey {
    union {
        struct { float X, Y; };
        unsigned __int64 Packed;
    };
    C3DVector GetPositionImpl() const;
    C3DVector GetPosition() const {
        C3DVector position = GetPositionImpl();
        return position;
    }
};

#ifdef FABLE_RETAIL_AMBIENT_EVENT_PASS32
struct CGridHeightProvider {
    virtual float GetHeight(CGridCellKey key) = 0;
    virtual long GetTrackId(CGridCellKey key) = 0;
};
#endif

struct CSequenceTrack {
    unsigned char Unrecovered00[0x0c];
    float Start, End;
    void Play(const C3DVector& position, float duration);
    void Finish(unsigned long index);
#ifdef FABLE_RETAIL_CSEQUENCETRACK_POSTFINISH
    // Opt-in (rows 0x00C363E0 / 0x00C36490): Finish's tail callee, out of line. Descriptive name (libpk has no PDB). Declaration only.
    void PostFinish(void* entry);                                // 0x00C363E0
#endif
};

struct CGridFractionVisitor : CGridCursorVisitor {
    CVector3* Fraction;
    CGridFractionVisitor(CVector3* fraction);
#ifdef FABLE_RETAIL_CGRIDCURSOR_VISITORS       // as in libpk/CGridCursor.h: the base is CResourceWorldVisitor
    virtual void Visit(CResourceWorld* world);
#else
    virtual void Visit(void* item);
#endif
};

struct CMaxValueVisitor : CGridCursorVisitor {
    float m_max;
    CMaxValueVisitor();
#ifdef FABLE_RETAIL_CGRIDCURSOR_VISITORS       // as in libpk/CGridCursor.h: the base is CResourceWorldVisitor
    virtual void Visit(CResourceWorld* world);
#else
    virtual void Visit(void* item);
#endif
};

CGridCellKey* __fastcall AddCellOffset(CGridCellKey* destination, const CGridCellKey& origin,
                              const C2DVector* offset);
#ifdef FABLE_RETAIL_CGRIDCURSOR_SCALECELLOFFSET
C2DVector* __fastcall ScaleCellOffset(C2DVector* destination, const C2DVector* source, float scale);   // 0x00C46F20; descriptive, as AddCellOffset 0x00C46E70
#endif
#endif
