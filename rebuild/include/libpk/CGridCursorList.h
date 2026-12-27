#ifndef FABLE_LIBPK_CGRIDCURSORLIST_H
#define FABLE_LIBPK_CGRIDCURSORLIST_H
// The list of the grid cursors of the resource registry (+0x08), ordered by cell size. Descriptive names (libpk has no PDB or RTTI). Each class is
// told by the tables Fable.exe stores: the abstract PKCTRList<T>, the keyed list over it and the list that owns the container (slots 0 to 3 the
// comparators, 16 TransferAllFrom, 17 FindByKey).
#ifndef FABLE_RETAIL_PKCTRKEYEDLIST_DTOR_INLINE
#define FABLE_RETAIL_PKCTRKEYEDLIST_DTOR_INLINE
#endif
#ifndef FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#endif
#ifndef FABLE_RETAIL_CGRIDCURSOR_LIST_KEY
#define FABLE_RETAIL_CGRIDCURSOR_LIST_KEY
#endif
#include "libpk/PKCTRKeyedList.h"
#include "libpk/PKCTRRedblackTree.h"
#include "libpk/CGridCursor.h"


class CGridCursorList : public PKCTRKeyedList<CGridCursor, float, &CGridCursor::GetCellSize> {   // table 0x012B4460, over 0x012B4340
public:
    CGridCursorList(PKCTRAllocator* allocator) : PKCTRKeyedList<CGridCursor, float, &CGridCursor::GetCellSize>(&m_tree), m_tree(allocator) { }
    virtual ~CGridCursorList() { }
    PKCTRRedblackTree m_tree;                 // +0x08
};

#endif // FABLE_LIBPK_CGRIDCURSORLIST_H
