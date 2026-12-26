// CRecordList<SDriverRecord>::CRecordList() -- an empty list that starts as a tree
// Leaf: ??0?$CRecordList@USDriverRecord@@@@QAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C305E0, 89 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Called by CBankData's constructor 0x00C2EED0. Class: libpk/CBankRecordLists.h.
// Naming (kit R1_LIST_OWNERS, 2026-12-24): the self was ??0CTypedContainer_00c305e0@@QAE@XZ.
#include "libpk/CBankRecordLists.h"

template <class T> CRecordList<T>::CRecordList()
    : m_list(1)
{
    m_list.MorphToTree();
}

template CRecordList<SDriverRecord>::CRecordList();
