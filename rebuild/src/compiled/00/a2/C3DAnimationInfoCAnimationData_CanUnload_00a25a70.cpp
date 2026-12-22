// C3DAnimationInfo::CAnimationData::CanUnload() -- an animation data block may be unloaded when its pending file read (if any) has finished, or, with no read pending, when neither the shared animation nor any per-id animation is referenced from elsewhere
// Leaf: ?CanUnload@CAnimationData@C3DAnimationInfo@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A25A70, 99 bytes (+13 int3), __fastcall, returns bool.
// Callees: CBankFileAsyncData::IsFinished 0x009D54E0, the map iterator increment 0x00A29E70 (out of line,
// on the iterator local; labelled rbtree_predecessor).
// Layout: as the landed constructor 0x00A2D5F0 -- the VC6-era map Animations {head, size} at +0x1C
// (node: colour, parent, left +8, right, then the pair {id, CCountedPointer<C3DAnimation2>} with the
// counted pointer's count block at node+0x18), SharedAnimation at +0x28 and FileData at +0x30, each a
// {object, count*} counted pointer (Ego_r.pdb has them 4 bytes later: its map is 16 bytes).
// Shape: the no-read-pending case is the `if` body (fall-through) and the IsFinished tail sits last;
// IsFinished returns an `unsigned char` and `? true : false` re-normalises it with `test al,al ; setne al`
// (`!= 0` gives `neg ; sbb ; neg`). "Referenced elsewhere" is an inline `count && *count > 1` test
// (unsigned: `jbe`). The map's end() is taken into a local before the loop, so the head stays in esi
// (the `it != Animations.end()` form re-reads it after every out-of-line increment); the iterator lives
// in the `push ecx` frame word.
// Model: engine/C3DAnimationInfo.h (its map node, counted pointers and CBankFileAsyncData).
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_C3DANIMATIONINFO
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/C3DAnimationInfo.h"
#include "engine/CBankFileAsyncData.h"

typedef std::pair<const unsigned long, CCountedPointer<C3DAnimation2> > CAnimationEntry;
template <> std::_Rb_tree_iterator<CAnimationEntry, std::_Const_traits<CAnimationEntry> >& std::_Rb_tree_iterator<CAnimationEntry, std::_Const_traits<CAnimationEntry> >::operator++();   // 0x00A29E70

template <class T> static inline bool IsShared(const CCountedPointer<T>& pointer) { return pointer.Info && pointer.Info->RefCount > 1; }

bool C3DAnimationInfo::CAnimationData::CanUnload() const
{
    if (!FileData.Data) {
        if (IsShared(SharedAnimation))
            return false;
        std::map<unsigned long, CCountedPointer<C3DAnimation2> >::const_iterator end = Animations.end();
        for (std::map<unsigned long, CCountedPointer<C3DAnimation2> >::const_iterator it = Animations.begin(); it != end; ++it)
            if (IsShared(it->second))
                return false;
        return true;
    }
    return FileData.Data->IsFinished() ? true : false;
}
