#ifndef FABLE_LIBPK_CSEGMENTFILE_H
#define FABLE_LIBPK_CSEGMENTFILE_H
#ifdef FABLE_RETAIL_CSEGMENTFILE_PASS23
#define FABLE_RETAIL_PKCBUFFEREDREADER_POLL_PASS23
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "libpk/PKCBufferedReader.h"
#include "libpk/PKCTRRedblackTree.h"
#include "libpk/PKCTRKeyedList.h"
#include "engine/CString.h"
#include "rebuild_abi.h"
// Descriptive names: original libpk symbols unavailable; see NAMING_EVIDENCE.
// Layout: native C3AAC0 constructs PKCBufferedReader at0; C3AA50/C3A9E0
// access range start+70,length+74,position+78; C3A9D0 destroys that first member.
class CBufferedRangeReader {
public:
 CBufferedRangeReader(void* source,unsigned long size);
 ~CBufferedRangeReader();
 long SetRange(unsigned long first,unsigned long count);
#ifdef FABLE_RETAIL_CBUFFEREDRANGEREADER_RESET
 // NF56 opt-in (row 0x00C3AA50 SetRange): the range reset out of line at 0x00C3A9C0 (zeroes RangeStart / RangeLength / ReadOffset,
 // +0x70/+0x74/+0x78). Descriptive name (no libpk symbol): the landed self row's method name Reset (there on the address-named stand-in
 // CReaderBase_00c4b300; NAME_FIXES). Declaration only.
 void Reset();
#endif
 long Read(void* buffer,long count);
#ifdef FABLE_RETAIL_CBUFFEREDRANGEREADER_GETPOSITION
 // Opt-in (rows 0x00C3AA40 / 0x00C2DA10): ReadOffset + RangeStart, out of line. Descriptive name (libpk has no PDB). Declaration only.
 unsigned long GetPosition() const;                                                           // 0x00C3AA40
#endif
 unsigned long GetCount() const;
 PKCBufferedReader Reader;
 unsigned long RangeStart,RangeLength,ReadOffset;
};
// Layout: allocated12bytes byC2DA20; all four C2DF40..DFBF comparators use
// CString at+8. Offset/Size also read by C2D9C0/C2DA10 segment-selection helpers.
struct CSegment {
 unsigned long Offset;
 long Size;
 CString Name;
 const CString& GetName() const { return Name; }   // descriptive: the key getter of the keyed list below; inline, no retail address
};
// The keyed list between PKCTRList<CSegment> and CSegmentList: native 012b4788 (deleting destructor C2DFC0, destructor C2DDE0,
// comparators C2DF40/60/80/A0, TransferAllFrom C2DEB0, FindByKey C2DF20); the CSegmentList table inherits all but the destructor.
typedef PKCTRKeyedList<CSegment, CString, &CSegment::GetName> CSegmentKeyedList;
// Layout: native012b47d0 has the shared16-slot list prefix and two keyed-list
// methods; C2E030 destroys the40-byte tree at+8 then the true list root.
class CSegmentList:public CSegmentKeyedList {
public:
 CSegmentList():CSegmentKeyedList(&Tree),Tree(0){}
#ifdef FABLE_RETAIL_CSEGMENTLIST_CTOR_ALLOCATOR
 // Native C2DFE0 (ret 4): impl4=&Tree8, vtable012b47d0, tree constructed C194F0 from the argument.
 CSegmentList(PKCTRAllocator* allocator);
#endif
#ifdef FABLE_RETAIL_CSEGMENTLIST_DTOR_OUTOFLINE
 // Native C2E030: out-of-line copy of the inline destructor (??_G C2E080 calls it).
 virtual ~CSegmentList();
#else
 virtual ~CSegmentList(){}
#endif
 PKCTRRedblackTree Tree;
};
// Layout: C2DA20/C2DBE0 construct/destroy reader0,error7c,list80/tree88.
// Reader is represented by composition: no invented virtual slots or suppressed
// vtable stores. Native wrapper constructor/destructor act on its first member.
class CSegmentFile {
public:
 CSegmentFile(void* source,unsigned long size);
 ~CSegmentFile();
#ifdef FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
 // Native C2D9C0/C2DA10/C2DA00; bank wrapper opt-in only.
 long OpenSegment(const CString& name);
 unsigned long GetPosition();
 int Read(void* buffer,int size);
#endif
 CBufferedRangeReader Reader;
 long ErrorCount;
 CSegmentList Segments;
};
FABLE_STATIC_ASSERT_AT(58, sizeof(PKCBufferedReader)==0x70);
FABLE_STATIC_ASSERT_AT(59, sizeof(CBufferedRangeReader)==0x7c);
FABLE_STATIC_ASSERT_AT(60, sizeof(CSegment)==12);
FABLE_STATIC_ASSERT_AT(61, sizeof(CSegmentList)==48);
FABLE_STATIC_ASSERT_AT(62, sizeof(CSegmentFile)==0xb0);
#endif
#endif
