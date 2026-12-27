#ifndef FABLE_ENGINE_CLINKEDLIST_H
#define FABLE_ENGINE_CLINKEDLIST_H
#include "rebuild_abi.h"
class CAInputProcess;class CLinkedListPosition;class CLinkedListScanInfo;
#ifdef FABLE_RETAIL_CLINKEDLISTPOSITION
// Opt-in (row 0x00A0D290): the class itself. Ego_r.pdb and FableWin.pdb: three pointers, the constructor and Clear; Fable.exe has it with Ego_r.pdb's 12 bytes.
// The constructor is inline there: CAInputProcess's constructor clears the three words behind its class table store.
class CBaseClass;
class CLinkedListPosition{
public:
 CLinkedListPosition() : Data(0), Next(0), Previous(0) { }
 void Clear();
 CBaseClass * Data;
 CLinkedListPosition * Next;
 CLinkedListPosition * Previous;
};
FABLE_STATIC_ASSERT(sizeof(CLinkedListPosition)==12);
#endif
template<class T>class CLinkedList;
// Layout: complete original Ego19edc/FW1a8cc,size16.
template<>class CLinkedList<CAInputProcess>{
private:
 CLinkedListPosition * Head;
 CLinkedListPosition * Tail;
 long NoEntries;
 CLinkedListScanInfo * FirstScanInfo;
protected:
 void AddScanInfo(CLinkedListScanInfo * p0) const;
 void RemoveScanInfo(CLinkedListScanInfo * p0) const;
 void CheckCurrentScansForRemoval(CLinkedListPosition * p0);
 void UpdateScansFromRemoval(CLinkedListPosition * p0);
public:
#ifdef FABLE_RETAIL_CLINKEDLIST_INLINE_CTOR
 CLinkedList() : Head(0), Tail(0), NoEntries(0), FirstScanInfo(0) { } // opt-in (row 0x00A0D4A0): inline in Fable.exe, no address of its own
#else
 CLinkedList();
#endif
 void InsertAtHead(CAInputProcess * p0, CLinkedListPosition * p1);
 void InsertAtTail(CAInputProcess * p0, CLinkedListPosition * p1);
 void InsertAfter(CAInputProcess * p0, CLinkedListPosition * p1, CLinkedListPosition * p2);
 void InsertBefore(CAInputProcess * p0, CLinkedListPosition * p1, CLinkedListPosition * p2);
 void Remove(CLinkedListPosition * p0);
 void SafeRemove(CLinkedListPosition * p0);
 void Empty();
 CAInputProcess * StartScanAtHead(CLinkedListScanInfo * p0) const;
 CAInputProcess * StartScanAtTail(CLinkedListScanInfo * p0) const;
 CAInputProcess * StartScanAtPosition(CLinkedListPosition * p0, CLinkedListScanInfo * p1) const;
 CAInputProcess * ScanForward(CLinkedListScanInfo * p0) const;
 CAInputProcess * ScanBackward(CLinkedListScanInfo * p0) const;
 void EndScan(CLinkedListScanInfo * p0) const;
 CAInputProcess * GetHead() const;
 CAInputProcess * GetTail() const;
 long GetNoEntries() const;
 void Validate() const;
};
FABLE_STATIC_ASSERT_AT(38, sizeof(CLinkedList<CAInputProcess>)==16);
#endif
