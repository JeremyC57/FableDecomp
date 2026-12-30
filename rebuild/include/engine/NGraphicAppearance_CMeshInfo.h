#ifndef FABLE_ENGINE_NGRAPHICAPPEARANCE_CMESHINFO_H
#define FABLE_ENGINE_NGRAPHICAPPEARANCE_CMESHINFO_H
#include "rebuild_abi.h"
// Original complete public12-byte mesh entry, both PDBs and native helper iterator stride12.
#ifdef FABLE_RETAIL_CMESHINFO_CONSTRUCT
// Opt-in (rows 0x00727C20 and 0x007E1990): the same class with the two constructors of the class records of both PDBs. FableWin.pdb has
// ??0CMeshInfo@NGraphicAppearance@@QAE@JM_N@Z; Fable.exe has it only expanded. CMeshInfo() is declared only.
namespace NGraphicAppearance { class CMeshInfo { public:
    CMeshInfo(long index, float size_x, bool primary_mesh) : Index(index), SizeX(size_x), PrimaryMesh(primary_mesh) { }
    CMeshInfo();
    long Index;float SizeX;unsigned char PrimaryMesh:1; }; }
#else
namespace NGraphicAppearance { class CMeshInfo { public: long Index;float SizeX;unsigned char PrimaryMesh:1; }; }
#endif
FABLE_STATIC_ASSERT_AT(6, sizeof(NGraphicAppearance::CMeshInfo)==12);
#ifdef FABLE_RETAIL_CLOTHING_MESH_LOOKUP_PASS33
#include "engine/CEngineTextureMorph.h"
class CIsMeshInfoWithIndex {
public:
    explicit CIsMeshInfoWithIndex(long index) : Index(index) {}
    bool operator()(const NGraphicAppearance::CMeshInfo& mesh) const { return mesh.Index == Index; }
private:
    long Index;
};

class CIsMeshAndMorphInfoWithIndex {
public:
    explicit CIsMeshAndMorphInfoWithIndex(long index) : Index(index) {}
    bool operator()(const std::pair<NGraphicAppearance::CMeshInfo, CEngineTextureMorphSet>& mesh) const {
        return mesh.first.Index == Index;
    }
private:
    long Index;
};
#endif
// Original global comparator classes, both PDBs; the real sort COMDATs call them.
class CSortPrimaryMeshesFirst { public: bool operator()(const NGraphicAppearance::CMeshInfo& lhs,const NGraphicAppearance::CMeshInfo& rhs) { return lhs.PrimaryMesh; } };
class CSortPrimaryMeshesLast { public: bool operator()(const NGraphicAppearance::CMeshInfo& lhs,const NGraphicAppearance::CMeshInfo& rhs) { return !lhs.PrimaryMesh; } };
// STLport 4.6 _algo.c / _algobase.h: parts of sort(first, last, comp) for CMeshInfo, off by default, one switch for each row pair; what the row calls out of line is declared only.
#if defined(FABLE_RETAIL_CMESHINFO_UNGUARDED_LINEAR_INSERT_BODY)   // rows 0x004C1EC0 0x004C1F10
namespace std {
template <class RandomAccessIter, class T, class Compare> void FABLE_FASTCALL __unguarded_linear_insert(RandomAccessIter last, T value, Compare comp)
{
    RandomAccessIter next = last;
    --next;
    while (comp(value, *next)) {
        *last = *next;
        last = next;
        --next;
    }
    *last = value;
}
}
#elif defined(FABLE_RETAIL_CMESHINFO_INSERTION_SORT_BODY)   // rows 0x004C5100 0x004C5190; __copy_backward 0x004C2070 comes from fable_containers.h
#include "stlport/fable_containers.h"
namespace std {
template <class _RAI, class _Tp, class _Compare> void FABLE_FASTCALL __unguarded_linear_insert(_RAI last, _Tp value, _Compare comp);
template <class R, class B> inline B copy_backward(R first, R last, B result)
{
    return __copy_backward(first, last, result, random_access_iterator_tag(), (int*)0);
}
template <class _RAI, class _Tp, class _Compare> inline void __linear_insert(_RAI first, _RAI last, _Tp value, _Compare comp)
{
    if (comp(value, *first)) {
        copy_backward(first, last, last + 1);
        *first = value;
    }
    else
        __unguarded_linear_insert(last, value, comp);
}
template <class _RAI, class _Compare> void FABLE_FASTCALL __insertion_sort(_RAI first, _RAI last, _Compare comp)
{
    if (first == last)
        return;
    for (_RAI i = first + 1; i != last; ++i)
        __linear_insert(first, i, *i, comp);
}
}
#elif defined(FABLE_RETAIL_CMESHINFO_FINAL_INSERTION_SORT_BODY)   // rows 0x004C5720 0x004C5770
namespace std {
template <class _RAI, class _Compare> void FABLE_FASTCALL __insertion_sort(_RAI first, _RAI last, _Compare comp);
template <class _RAI, class _Tp, class _Compare> void FABLE_FASTCALL __unguarded_insertion_sort_aux(_RAI first, _RAI last, _Tp*, _Compare comp);
template <class _RAI, class _Compare> void FABLE_FASTCALL __final_insertion_sort(_RAI first, _RAI last, _Compare comp)
{
    if (last - first > 16) {
        __insertion_sort(first, first + 16, comp);
        __unguarded_insertion_sort_aux(first + 16, last, (NGraphicAppearance::CMeshInfo*)0, comp);
    }
    else
        __insertion_sort(first, last, comp);
}
}
#endif
#endif
