// CRecordList<SSampleHeader>::CRecordList() -- an empty list that starts as a tree
// Leaf: ??0?$CRecordList@USSampleHeader@@@@QAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C304F0, 89 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Called by CBankData's constructor 0x00C2EED0. Class: libpk/CBankRecordLists.h.
// Naming (kit C_PKTABLES_3, 2026-12-25): the self was ??0CTypedContainer_00c304f0@@QAE@XZ.
#include "libpk/CBankRecordLists.h"

template <class T> CRecordList<T>::CRecordList()
    : m_list(1)
{
    m_list.MorphToTree();
}

template CRecordList<SSampleHeader>::CRecordList();
