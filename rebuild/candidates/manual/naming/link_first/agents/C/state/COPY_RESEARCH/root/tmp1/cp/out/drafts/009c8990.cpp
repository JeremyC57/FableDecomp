// 009c8990 NGameText::CDataBank::GetAllTextEntriesForNarrator
// Leaf: ?GetAllTextEntriesForNarrator@CDataBank@NGameText@@QBEXABVCCharString@@AAV?$set@KU?$less@K@std@@V?$allocator@K@2@@std@@K@Z
// Flags:
#include <string.h>
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_SET_CLEAR
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CArray.h"
// Layout: original char-string data is17 packed bytes (13-byte Data followed by unaccessed reference count).
// Only the address of Data is used here; byte storage preserves the original size without new packing.
template<class T>class CBasicString{unsigned char unobservedStringState[13];public:bool operator==(const T*)const;};
class CCharStringData{public:CBasicString<char>Data;private:unsigned char unobservedReferenceCount[4];};
class CCharString{protected:CCharStringData*PStringData;public:bool operator==(const char*text)const{if(!PStringData){if(strcmp(text,"")==0)return true;return false;}return PStringData->Data==text;}};
#define CIVCountedPointeeBase CIVCountedPointeeBaseFields
#include "engine/CIVCountedPointeeBase.h"
#undef CIVCountedPointeeBase
#define CResource CResourceFields
#include "engine/CResource.h"
#undef CResource
class CIVCountedPointeeBase{private:mutable unsigned long IVRefCount;public:virtual~CIVCountedPointeeBase();virtual void Delete()const;void AddRef()const{++IVRefCount;}long Release()const{return --IVRefCount;}long GetRefCount()const{return IVRefCount;}};
class CResource:public CIVCountedPointeeBase{unsigned char unobservedResourceState[sizeof(CResourceFields)-sizeof(CIVCountedPointeeBase)];};
template<class T>class CIVCountedPointer{private:CIVCountedPointeeBase*Object;public:CIVCountedPointer(T*p=0):Object(const_cast<CIVCountedPointeeBase*>(static_cast<const CIVCountedPointeeBase*>(p))){if(Object)Object->AddRef();}
 CIVCountedPointer(const CIVCountedPointer&p):Object(p.Object){if(Object)Object->AddRef();}
 ~CIVCountedPointer(){Release();}void Release(){if(Object){CIVCountedPointeeBase*object=Object;if(object->Release()==0)object->Delete();Object=0;}}T*Get()const{return static_cast<T*>(Object);}T*operator->()const{return Get();}};
#define CBankFile CBankFileFields
#include "engine/CBankFile.h"
#undef CBankFile
class CBankFile:public CBankFileFields{public:unsigned long GetEntryDataType(unsigned long)const;};

namespace NGameText{
class CTextEntry;
class CDataBankEntry{};
class CDataBankTextEntry:public CDataBankEntry{private:CIVCountedPointer<CTextEntry>PText;long NarratorIndex;public:long GetNarratorIndex()const{return NarratorIndex;}};
class CGroupEntry:public CResource{private:CArray<long>Entries;public:const CArray<long>&GetTextEntries()const{return Entries;}};
// Layout: original CBankFileAsync first base and CResourceBank second base flatten into this1e0-byte prefix.
// Original Entries is CArray<CDataBankEntry*>; donor254 becomes native1e0 after container/base shrinkage.
class CDataBank:public CBankFile{private:unsigned char unobservedBankState[0x1e0-sizeof(CBankFile)];CArray<CDataBankEntry*>Entries;
public:long ConvertNarratorNameToIndex(const CCharString&)const;CIVCountedPointer<const CGroupEntry>GetPGroupEntry(unsigned long,bool)const;
 const CDataBankTextEntry*GetTextInfo(unsigned long n)const{if(GetEntryDataType(n)==0)return static_cast<const CDataBankTextEntry*>(Entries[n]);return 0;}
 void GetAllTextEntriesForNarrator(const CCharString&,std::set<unsigned long>&,unsigned long)const;
};


void CDataBank::GetAllTextEntriesForNarrator(const CCharString& narrator, std::set<unsigned long>& entries, unsigned long minIndex) const
{
    entries.clear();
    long narratorIndex = ConvertNarratorNameToIndex(narrator);
    if (narratorIndex == -1 && !(narrator == ""))
        return;
    long count = Entries.size();
    for (long i = 1; i < count; ++i) {
        if (GetEntryDataType(i) == 0) {
            const CDataBankTextEntry* entry = GetTextInfo(i);
            if (entry) {
                long speaker = entry->GetNarratorIndex();
                if ((speaker == narratorIndex || (narrator == "" && speaker == -1)) && (unsigned long)i >= minIndex)
                    entries.insert(i);
            }
        } else if (GetEntryDataType(i) == 1) {
            const CArray<long>& members = GetPGroupEntry(i, true)->GetTextEntries();
            for (unsigned long j = 0; j < members.size(); ++j) {
                const CDataBankTextEntry* entry = GetTextInfo(members[j]);
                if (entry) {
                    long speaker = entry->GetNarratorIndex();
                    if (speaker == narratorIndex || (narrator == "" && speaker == -1)) {
 long value=members[j];if((unsigned long)value>=minIndex)entries.insert((unsigned long)value);
 }
                }
            }
        }
    }
}
}