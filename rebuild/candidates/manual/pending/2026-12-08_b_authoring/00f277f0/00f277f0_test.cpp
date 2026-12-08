#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CDEFCLASSBASE_CTOR_SUBDEF_FRIEND
// Flags: /Og- /d2vol5
// Inline-budget: retail expands both backward-copy wrappers, the temporary element copy, and both placement loops. Each loop calls the element copy constructor.
#define FABLE_RETAIL_PASS22_SCOREBOARD_ORIGINAL_OVERFLOW_SCOPE
#ifdef _MSC_VER
#pragma optimize("g",on)
#endif
#define FABLE_RETAIL_STLP_FALSE_TAG_POD
#define FABLE_RETAIL_CHEROSOULSCREATUREDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_CHEROSOULSCREATUREDEF_TRANSFER_AND_SIZE
#define FABLE_RETAIL_CHEROSOULSCREATUREDEF_COPY
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
// Leaf: ?_M_fill_insert@?$vector@VCHeroSoulsCreatureDef@@V?$allocator@VCHeroSoulsCreatureDef@@@std@@@std@@IAEXPAVCHeroSoulsCreatureDef@@IABV3@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_DECL_ONLY
#define FABLE_RETAIL_PASS22_CPSCLIGHT_DATABASE_SERIALISE
#define FABLE_RETAIL_CHEROSOULSCREATUREDEF_OPERATOR_ASSIGN

#include "engine/CHeroSoulsCreatureDef.h"
#include "stlport/fable_containers.h"
#include <cstdio>
#include "engine/CDefString.h"
#include <cstdlib>
#include <cassert>
#include <new>
typedef CHeroSoulsCreatureDef Element;
typedef std::vector<Element> Storage;
template<> void Storage::_M_fill_insert(Element*,unsigned int,const Element&);
class Rows : public Storage {
public:
    void Fill(unsigned pos,unsigned count,const Element& value) {
        _M_fill_insert(begin()+pos,count,value);
    }
    void Prepare(unsigned count,unsigned capacity) {
        this->_M_start=capacity?static_cast<Element*>(std::malloc(capacity*sizeof(Element))):0;
        this->_M_finish=this->_M_start;
        this->_M_end_of_storage._M_data=capacity?this->_M_start+capacity:0;
        while (count--) { new(this->_M_finish) Element; ++this->_M_finish; }
    }
};
static int live=0;
void CIVCountedPointeeBase::Delete() const { std::abort(); }
CResource::CResource() : ResourceList(0),PrevResource(0),NextResource(0),ResourceSize(0),LastUsedFrame(0) { IVRefCount=0; }
CResource::~CResource() {}
bool CResource::UnloadResource(){std::abort();}
unsigned long CResource::GetUnloadableMemory()const{std::abort();}
bool CResource::IsResourceLoaded()const{std::abort();}
void CResource::OnResourceLoaded(){std::abort();}
bool CResource::CanAbortResourceLoad(long)const{std::abort();}
void CResource::OnResourceLoadAborted(){std::abort();}
unsigned long CResource::GetDebugMemoryInUse()const{std::abort();}
void CResource::ResetDebugMemoryInUse(){std::abort();}
bool CDefClassBase::UnloadResource(){std::abort();}
CDefString CDefClassBase::GetInstantiationName()const{std::abort();}
void CDefClassBase::SetInstantiationName(CDefString){std::abort();}
void CDefClassBase::AddSubDef(const CCharString&,long,long){std::abort();}
void CDefClassBase::RemoveSubDef(const CCharString&){std::abort();}
CDefClassBase::CSubDefInfo* CDefClassBase::GetPSubDefInfo(const CCharString&){std::abort();}
const CDefClassBase::CSubDefInfo* CDefClassBase::GetPSubDefInfo(const CCharString&)const{std::abort();}
bool CDefClassBase::IsParentDef()const{std::abort();}
void CDefClassBase::PostTransfer(){std::abort();}
void CDefClassBase::InternalSaveBinary(CDataOutputStream&){std::abort();}
void CDefClassBase::InternalLoadBinary(CDataInputStream&){std::abort();}
void CDefClassBase::Validate(const CValidateDefinitionInitBase&,const CCharString&)const{std::abort();}
CVectorMap<unsigned long,CDefClassBase::CSubDefInfo,CKeyPairCompareLess<unsigned long,CDefClassBase::CSubDefInfo> >* CDefClassBase::GetPSubDefInfoMap(){std::abort();}

CSubDefClassBase::CSubDefClassBase() {}
CDefClassBase::CDefClassBase(const CDefClassBase& x):CDefPointeeBase(x) {
    PDefManager=x.PDefManager;GlobalIndex=x.GlobalIndex;
    Setup=x.Setup;Template=x.Template;DefaultValsApplied=x.DefaultValsApplied;
}
CCharString::CCharString():PStringData(0) {++live;}
CCharString::CCharString(const CCharString& x):PStringData(x.PStringData) {++live;}
CCharString::~CCharString() {--live;}
CHeroSoulsCreatureDef::CHeroSoulsCreatureDef():NumCreatures(0) {}
CHeroSoulsCreatureDef& CHeroSoulsCreatureDef::operator=(const CHeroSoulsCreatureDef& x) {
    GlobalIndex=x.GlobalIndex; NumCreatures=x.NumCreatures;return *this;
}
void CHeroSoulsCreatureDef::Transfer(CPersistContext&) {std::abort();}
void CHeroSoulsCreatureDef::Copy(const CDefClassBase*) {std::abort();}
unsigned long CHeroSoulsCreatureDef::GetSizeofClass() {return sizeof(Element);}
namespace std {
template<> Element* FABLE_FASTCALL uninitialized_fill_n<Element*,unsigned int,Element>(Element* p,unsigned int n,const Element& x) {
    while(n--) {new(p) Element(x);++p;} return p;
}
}
int main() {
    unsigned cases=0;
    for(unsigned count=0;count<=8;++count) for(unsigned spare=0;spare<=5;++spare)
    for(unsigned where=0;where<=count;++where) for(unsigned reps=1;reps<=5;++reps)
    for(unsigned alias=0;alias<=count;++alias) {
        {
            Rows rows; rows.Prepare(count,count+spare); Element external;
            external.NumCreatures=-1;external.GlobalIndex=310;
            unsigned i;
            for(i=0;i<count;++i) {rows[i].NumCreatures=i+10;rows[i].GlobalIndex=400+i;}
            const Element& value=alias==count?external:rows[alias];
            long num=value.NumCreatures, index=value.GlobalIndex;
            rows.Fill(where,reps,value);assert(rows.size()==count+reps);
            for(i=0;i<rows.size();++i){
                if (i>=where && i<where+reps) {
                    assert(rows[i].NumCreatures==num && rows[i].GlobalIndex==index);
                } else {
                    unsigned original=i<where?i:i-reps;
                    assert(rows[i].NumCreatures==long(original+10) && rows[i].GlobalIndex==long(400+original));
                }
            }
        }
        assert(live==0);++cases;
    }
    std::printf("00f277f0_TEST PASS %u\n",cases);return 0;
}
