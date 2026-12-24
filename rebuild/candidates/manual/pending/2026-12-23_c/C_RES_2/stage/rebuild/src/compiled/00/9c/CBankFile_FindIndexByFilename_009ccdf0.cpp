// CBankFile::FindIndexByFilename(const CCharString&, long) -- find a normalized basename, optionally restricting its entry type.
// Leaf: ?FindIndexByFilename@CBankFile@@QBEKABVCCharString@@J@Z
// Plan phase 5 (2026-11-05), CArray wave: the local CArray stand-in replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>). Also: the local CArray's pointer members First/Last are the header CArray's (public STLport vector<T>) begin() / end() (STLport vector start +0 / finish +4).
// Retail: 0x009CCDF0, 242 bytes. Leaf: FindIndexByFilename
// CBankFile.h donor arrays/maps are 16 bytes versus retail12. RuntimeData+20,
// PackedDataType+58 and FilenameIndices+c4 therefore require this retail model.
// Shared fable_string.h supplies CCharString; ToLower is missing and declared in a
// method-only view of the same one-pointer object. Calls ConvertPathToFilename009CBE10,
// ToLower0099ED10, destructor0099EAE0, upper_bound009D2B50, lower_bound0042AD34,
// packed lookup00A629F0. Node color/parent/left/right/key/value at0/4/8/c/10/14.
#ifndef FABLE_WIDE_STRING_HOST_TYPES
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_MULTIMAP_EQUAL_RANGE
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "fable_string.h"
#endif
struct CCharStringLowerView { void* PStringData; CCharString ToLower() const; }; //0099ED10
inline CCharString ToLower(const CCharString& s) { return reinterpret_cast<const CCharStringLowerView&>(s).ToLower(); }
struct CFilenameNode {
    long Color; CFilenameNode* Parent; CFilenameNode* Left; CFilenameNode* Right;
    CCharString Key; unsigned long Value;
};
inline CFilenameNode* NextFilenameNode(CFilenameNode* p) {
    if (p->Right) { p=p->Right; while(p->Left) p=p->Left; }
    else { CFilenameNode* parent=p->Parent; while(p==parent->Right) {p=parent;parent=parent->Parent;} if(p->Right!=parent) p=parent; }
    return p;
}
struct CRuntimeData { unsigned long DataOffset,DataSize; unsigned char DataType; bool Valid; };
#include "engine/CArray.h"
struct CPackedUIntArray {
    unsigned long* PackedInts;unsigned long Size;unsigned char Bits;unsigned long Bias;
    unsigned long operator[](unsigned long) const; //00A629F0
};
class CBankFile { public:
    void* VTable;unsigned long Size;
    CArray<CCharString> Symbols; CArray<unsigned long> Checksums;
    CArray<CRuntimeData> RuntimeData; CArray<void*> UpdateData;
    CPackedUIntArray PackedDataOffset,PackedDataSize,PackedDataType,PackedValid;
    unsigned char _otherBankState[0x4c];
    std::multimap<CCharString,unsigned long> FilenameIndices;
    private: CCharString ConvertPathToFilename(const CCharString&) const; public: //009CBE10
    unsigned long GetDataType(unsigned long i) const { if(PackedDataType.Size) return PackedDataType[i-1];return RuntimeData.begin()[i].DataType; }
    unsigned long FindIndexByFilename(const CCharString&,long) const;
};
unsigned long CBankFile::FindIndexByFilename(const CCharString& path,long type) const
{
    CCharString name=reinterpret_cast<const CCharStringLowerView&>(static_cast<const CCharString&>(ConvertPathToFilename(path))).ToLower();
    typedef std::multimap<CCharString,unsigned long>::const_iterator CIndexIterator;
    std::pair<CIndexIterator,CIndexIterator> range=FilenameIndices.equal_range(name);
    CFilenameNode* end=(CFilenameNode*)range.second._M_node;
    CFilenameNode* p=(CFilenameNode*)range.first._M_node;
    for(;p!=end;p=NextFilenameNode(p)) {
        unsigned long index=p->Value;
        if(type==-1 || GetDataType(index)==(unsigned long)type) return index;
    }
    return 0;
}
