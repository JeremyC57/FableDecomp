// Leaf: ?Sort@CVectorMap_T_20_00a73770@@QAEXXZ
// CVectorMap<T_20_00a73770>::Sort() -- sort the vector map's elements with its Compare and clear the Dirty flag
// Renamed (fistp2, 2026-10-24) from CGuiVarTransferBool::TransferToGui @ 00/a7/CGuiVarTransferBool_TransferToGui_00a73770.cpp: body = `sort(begin (+0), end (+4), Compare (+0xC)) ; Dirty (+0xD) = false` on the retail sorted-vector-map layout (GOTCHAS: CVectorMap = 12-byte vector + empty Compare at +0xC + bool Dirty at +0xD); the callee is labelled `_global::Sort_SElement20_00a735a0` (element size 20); the CGuiVarTransferBool::TransferToGui label is propagated nonsense; element type not recoverable, method name descriptive
// CVectorMap_T_20_00a73770::Sort @ 0x00a73770
class CCharString;
class C3DHelperPoint;
namespace std {
template <class T1, class T2> struct pair;
template <class _RandomAccessIter, class _Compare> void __fastcall sort(_RandomAccessIter __first, _RandomAccessIter __last, _Compare __comp);
}
template <class T> class CCompareString { };
typedef std::pair<CCharString, C3DHelperPoint> TElem;

struct CVectorMap_T_20_00a73770 {                    // CVectorMap: STLport vector, Compare, Dirty
    TElem* _M_start;                     // +0x00
    TElem* _M_finish;                    // +0x04
    TElem* _M_end_of_storage;            // +0x08
    CCompareString<C3DHelperPoint> Compare;    // +0x0c
    bool   Dirty;                        // +0x0d
    void Sort();
};

void CVectorMap_T_20_00a73770::Sort()
{
    std::sort(_M_start, _M_finish, Compare);
    Dirty = false;
}