// CRecordList<SDriverRecord>::~CRecordList() -- deletes the records
// Leaf: ??1?$CRecordList@USDriverRecord@@@@QAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C30640, 135 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Called by CBankData's destructor 0x00C2EF30. Class: libpk/CBankRecordLists.h.
// Naming (kit R1_LIST_OWNERS, 2026-12-24): the self was ??1CTypedContainer_00c30640@@QAE@XZ.
void __cdecl operator delete(void* block) throw();       // MSVCR71 import thunk 0x00BFE9BC
#include "libpk/CBankRecordLists.h"

template <class T> CRecordList<T>::~CRecordList()
{
    while (T* record = m_list.GetFirst()) {
        m_list.Remove(record);
        delete record;
    }
}

template CRecordList<SDriverRecord>::~CRecordList();
