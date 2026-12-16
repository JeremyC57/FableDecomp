// std::map<EObjectAugmentationType, CObjectAugmentationSoundSet>::operator[](const key_type& k) -- STLport subscript on an augmentation sound map: lower_bound, insert (k, CObjectAugmentationSoundSet()) when absent, return the sound set
// Leaf: ??A?$map@W4EObjectAugmentationType@@VCObjectAugmentationSoundSet@@U?$less@W4EObjectAugmentationType@@@std@@V?$allocator@U?$pair@$$CBW4EObjectAugmentationType@@VCObjectAugmentationSoundSet@@@std@@@4@@std@@QAEAAVCObjectAugmentationSoundSet@@ABW4EObjectAugmentationType@@@Z
// Port (P4B_STL4, PLAN4 rulings R7 / C5-R1: the shared header's emitted spelling is canonical; R7 port class, the callee takes
//   what the ported caller relocates to): the row-local STLport model is replaced by the unmodified stlport/fable_map.h
//   (FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY, FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY, FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27, FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY, FABLE_RETAIL_STLP_MAP); the row keeps its element types. LEAFEQ PASS against HEAD (same bytes and
//   relocations under the respell map).
//   Was ??A?$map@W4EObjectAugmentationType@@VCObjectAugmentationSoundSet@@U?$less@W4EObjectAugmentationType@@@std@@@std@@QAEAAVCObjectAugmentationSoundSet@@ABW4EObjectAugmentationType@@@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0076AFF0, 183 bytes, `ret 4`.
// Callers: 0x00766C63 and 0x00766D06 (CTCObjectAugmentations, on InitSounds / LoopingSounds).
// Callees: CCharString(const char*, long) 0x0099EBF0 with the shared empty literal 0x0122D70E (the inline
//   CObjectAugmentationSoundSet default constructor, as the landed out-of-line 0x00765CC0), CCharString copy
//   constructor 0x0099EC30 (the value_type temporary), _Rb_tree::insert_unique(iterator, const value_type&) 0x0076A700
//   (hinted insert, iterator returned through the hidden pointer), ~CCharString 0x0099EAE0 (twice: the temporary pair, then
//   the default sound set).
// Identity: Ego_r.pdb CTCObjectAugmentations::InitSounds / LoopingSounds = map<EObjectAugmentationType,
//   CObjectAugmentationSoundSet>; the value is node + 0x14 (key at node + 0x10, signed `jl`/`jge` compares).
// Shape: STLport 4.x `map::operator[]` verbatim (the landed 0x005B3100 model in a speed TU): the lower_bound walk
//   is inlined; `_Tp()` is a named local of the insert block (Played = false stored before the string constructor,
//   Handle = -1 after it), the value_type temporary below it, the iterator argument built in its slot and the
//   insert result written into the dead `k` slot. map::insert is STLport's inline forwarder to the tree's
//   insert_unique, so the result is re-read from that slot (`mov esi,[esp+2Ch]`, the landed 0x009AC530 lesson).
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_MAP
#include <new>
#include "stlport/fable_map.h"
enum EObjectAugmentationType { OBJECT_AUGMENTATION_TYPE_NONE };

class CCharString {
public:
    void* PStringData;                                      // +0x00
    CCharString(const char* text, long length);             // 0x0099EBF0
    CCharString(const CCharString& other);                  // 0x0099EC30
    ~CCharString();                                         // 0x0099EAE0
};

class CObjectAugmentationSoundSet { public:                        // Ego_r.pdb, 12 bytes
    bool          Played;                                   // +0x00
    CCharString   Sound;                                    // +0x04
    unsigned long Handle;                                   // +0x08
    CObjectAugmentationSoundSet() : Played(false), Sound("", -1), Handle(0xFFFFFFFF) { }   // 0x00765CC0 out of line
};

namespace std {
template CObjectAugmentationSoundSet& map<EObjectAugmentationType, CObjectAugmentationSoundSet>::operator[](const EObjectAugmentationType&);
}
