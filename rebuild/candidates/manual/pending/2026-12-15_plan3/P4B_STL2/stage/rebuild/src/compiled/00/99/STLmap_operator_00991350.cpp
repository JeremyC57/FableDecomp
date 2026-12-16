// std::map::operator[](const CPendingObjectSortKey& k) -- STLport subscript of CThreadedFileManager's device-queue map<CPendingObjectSortKey, CFileObject*>: lower_bound the key, insert {key, null} at that hint when absent, return a reference to the mapped pointer
// Leaf: ??A?$map@VCPendingObjectSortKey@CThreadedFileManager@@PAVCFileObject@2@U?$less@VCPendingObjectSortKey@CThreadedFileManager@@@std@@V?$allocator@U?$pair@$$CBVCPendingObjectSortKey@CThreadedFileManager@@PAVCFileObject@2@@std@@@5@@std@@QAEAAPAVCFileObject@CThreadedFileManager@@ABVCPendingObjectSortKey@3@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00991350, 124 bytes (+ int3 padding), __fastcall `ret 4`.
// Identity: twin of the landed map<unsigned long, CFileObject*>::operator[] 0x009913D0 (its header names this row); callers
//   CThreadedFileManager::SetObjectPriority 0x0098EFF0, AddObject 0x0098F0F0 and 0x0098EC90. Key layout and operator<
//   (FableWin.pdb `CPendingObjectSortKey::operator<(const CPendingObjectSortKey&) const`) as the landed _M_lower_bound
//   0x009901D0 models them.
// Callees: _M_lower_bound @ 0x009901D0 (landed; node pointer in eax), insert_unique(iterator, const value_type&) @ 0x00990DC0
//   (the hint insert; iterator built in its slot, result through the dead `k` slot).
// Port (P4B_STL2, PLAN4 rulings R7 / C5-R1 / STL-R2 item 3 / C6-R2): the row-local STLport model and its same-TU noinline
//   insert_unique stand-in are replaced by the unmodified shared stlport/fable_map.h (FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE, FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY, FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY, FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27, FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY, FABLE_RETAIL_STLP_MAP);
//   the row keeps its key / value classes. Self unchanged; its two callees take the header's spelling (R7 port class):
//   0x009901D0 _M_lower_bound private const (QBE -> ABE, the spelling 0x00990CD0 already binds there) and 0x00990DC0
//   insert_unique(iterator, const value_type&) on _Rb_tree_iterator<V, _Nonconst_traits<V> >. Proof: the self's COMDAT under both
//   callee pairs (two LEAFEQ lines), 0 gained NEQ.
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_MAP
#include <new>
#include "stlport/fable_map.h"

class CThreadedFile { public:
    unsigned char _pad00[0x14];
    unsigned long PhysicalSortKey;             // +0x14
};
class CThreadedFileObjectDesc { public:
    void*         PDst;                        // +0x00
    unsigned long FilePos;                     // +0x04
    unsigned char _pad08[0x10];
};
class CThreadedFileManager {
public:
    class CFileObject {                        // a class in the PDB name sets
    public:
        CThreadedFileObjectDesc Desc;          // +0x00
        unsigned long  UID;                    // +0x18
        long           LoadingStatus;          // +0x1C
        void*          Overlapped;             // +0x20
        CThreadedFileManager* PManager;        // +0x24
        CThreadedFile* PFile;                  // +0x28
    };
    class CPendingObjectSortKey {
    public:
        CFileObject* Object;
        bool operator<(const CPendingObjectSortKey& o) const
        {
            unsigned long key = Object->PFile->PhysicalSortKey;
            unsigned long otherKey = o.Object->PFile->PhysicalSortKey;
            if (key < otherKey)
                return true;
            if (key > otherKey)
                return false;
            if (Object->Desc.FilePos < o.Object->Desc.FilePos)
                return true;
            if (Object->Desc.FilePos > o.Object->Desc.FilePos)
                return false;
            return Object < o.Object;
        }
    };
};

   // namespace std

template CThreadedFileManager::CFileObject*& std::map<CThreadedFileManager::CPendingObjectSortKey, CThreadedFileManager::CFileObject*>::operator[](const CThreadedFileManager::CPendingObjectSortKey&);