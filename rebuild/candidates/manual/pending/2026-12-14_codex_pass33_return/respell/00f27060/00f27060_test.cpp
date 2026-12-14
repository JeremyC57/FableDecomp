#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CDEFCLASSBASE_CTOR_SUBDEF_FRIEND
#ifdef FABLE_TEST_OVERFLOW_OWNER
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#else
#define FABLE_RETAIL_PASS22_SCOREBOARD_ORIGINAL_OVERFLOW_SCOPE
#endif
#define FABLE_RETAIL_STLP_FALSE_TAG_POD
#define FABLE_RETAIL_CHEROSOULSCREATUREDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_CHEROSOULSCREATUREDEF_TRANSFER_AND_SIZE
#define FABLE_RETAIL_CHEROSOULSCREATUREDEF_COPY
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
// Leaf: ?_M_fill_insert@?$vector@VCHeroSoulsCreatureDef@@V?$allocator@VCHeroSoulsCreatureDef@@@std@@@std@@QAEXPAVCHeroSoulsCreatureDef@@IABV3@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_DECL_ONLY
#define FABLE_RETAIL_CHEROSOULSCREATUREDEF_OPERATOR_ASSIGN

#include "engine/CHeroSoulsCreatureDef.h"
#include "stlport/fable_containers.h"

// Vector storage owns exact elements. Destroy the element in place without virtual dispatch.
namespace std {
template<> inline void _Destroy(CHeroSoulsCreatureDef* p)
{
    p->CHeroSoulsCreatureDef::~CHeroSoulsCreatureDef();
}
}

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
    static void CheckOverflow() {
#ifndef FABLE_TEST_OVERFLOW_OWNER
        typedef void (Storage::*Overflow)(Element*,const Element&,const std::__false_type&,unsigned int,bool);
        Overflow fn=&Rows::_M_insert_overflow;
        assert(fn!=0);
#endif
    }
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
inline void CIVCountedPointeeBase::Delete() const { std::abort(); }
inline CResource::CResource() : ResourceList(0),PrevResource(0),NextResource(0),ResourceSize(0),LastUsedFrame(0) { IVRefCount=0; }
inline CResource::~CResource() {}
inline bool CResource::UnloadResource(){std::abort();}
inline unsigned long CResource::GetUnloadableMemory()const{std::abort();}
inline bool CResource::IsResourceLoaded()const{std::abort();}
inline void CResource::OnResourceLoaded(){std::abort();}
inline bool CResource::CanAbortResourceLoad(long)const{std::abort();}
inline void CResource::OnResourceLoadAborted(){std::abort();}
inline unsigned long CResource::GetDebugMemoryInUse()const{std::abort();}
inline void CResource::ResetDebugMemoryInUse(){std::abort();}
inline bool CDefClassBase::UnloadResource(){std::abort();}
inline CDefString CDefClassBase::GetInstantiationName()const{std::abort();}
inline void CDefClassBase::SetInstantiationName(CDefString){std::abort();}
inline void CDefClassBase::AddSubDef(const CCharString&,long,long){std::abort();}
inline void CDefClassBase::RemoveSubDef(const CCharString&){std::abort();}
inline CDefClassBase::CSubDefInfo* CDefClassBase::GetPSubDefInfo(const CCharString&){std::abort();}
inline const CDefClassBase::CSubDefInfo* CDefClassBase::GetPSubDefInfo(const CCharString&)const{std::abort();}
inline bool CDefClassBase::IsParentDef()const{std::abort();}
inline void CDefClassBase::PostTransfer(){std::abort();}
inline void CDefClassBase::InternalSaveBinary(CDataOutputStream&){std::abort();}
inline void CDefClassBase::InternalLoadBinary(CDataInputStream&){std::abort();}
inline void CDefClassBase::Validate(const CValidateDefinitionInitBase&,const CCharString&)const{std::abort();}
inline CVectorMap<unsigned long,CDefClassBase::CSubDefInfo,CKeyPairCompareLess<unsigned long,CDefClassBase::CSubDefInfo> >* CDefClassBase::GetPSubDefInfoMap(){std::abort();}

inline CSubDefClassBase::CSubDefClassBase() {}
inline CDefClassBase::CDefClassBase(const CDefClassBase& x):CDefPointeeBase(x) {
    PDefManager=x.PDefManager;GlobalIndex=x.GlobalIndex;
    Setup=x.Setup;Template=x.Template;DefaultValsApplied=x.DefaultValsApplied;
}
inline CCharString::CCharString():PStringData(0) {++live;}
inline CCharString::CCharString(const CCharString& x):PStringData(x.PStringData) {++live;}
inline CCharString::~CCharString() {--live;}
inline CHeroSoulsCreatureDef::CHeroSoulsCreatureDef():NumCreatures(0) {PDefManager=0;Setup=Template=DefaultValsApplied=0;}
inline CHeroSoulsCreatureDef& CHeroSoulsCreatureDef::operator=(const CHeroSoulsCreatureDef& x) {
    GlobalIndex=x.GlobalIndex; NumCreatures=x.NumCreatures;return *this;
}
inline void CHeroSoulsCreatureDef::Transfer(CPersistContext&) {std::abort();}
inline void CHeroSoulsCreatureDef::Copy(const CDefClassBase*) {std::abort();}
inline unsigned long CHeroSoulsCreatureDef::GetSizeofClass() {return sizeof(Element);}
namespace std {
template<> inline Element* FABLE_FASTCALL uninitialized_fill_n<Element*,unsigned int,Element>(Element* p,unsigned int n,const Element& x) {
    while(n--) {new(p) Element(x);++p;} return p;
}
}
template<class T> void require(T address) { assert(address!=0); }
struct BaseFixture : CSubDefClassBase {
    BaseFixture(const CSubDefClassBase& x) : CSubDefClassBase(x) {}
    virtual void Transfer(CPersistContext&) { std::abort(); }
    virtual void Copy(const CDefClassBase*) { std::abort(); }
    virtual unsigned long GetSizeofClass() {return sizeof(BaseFixture);}
};
int main() {
    require(&CHeroSoulsCreatureDef::operator=);
    require(&std::uninitialized_fill_n<Element*,unsigned int,Element>);
    {
        Element source;
        source.GlobalIndex=21;
        source.NumCreatures=3;
        BaseFixture base(source);
        assert(base.GlobalIndex==21);
        CCharString name(source.CreatureType);
        Element copy(source);
        assert(copy.GlobalIndex==21 && copy.NumCreatures==3);
        assert(live==5 && copy.GetSizeofClass()==sizeof(Element));
        source.NumCreatures=7;
        assert(copy.NumCreatures==3);
    }
    assert(!live);
    for(int i=0;i<4096;++i) {
        Element* ptr=new Element;
        assert(live==2);
        CDefClassBase* base=ptr;
        delete base;
        assert(!live);
    }
    Rows::CheckOverflow();
    unsigned cases=0;
    for(unsigned count=0;count<=8;++count) for(unsigned spare=0;spare<=5;++spare)
    for(unsigned where=0;where<=count;++where) for(unsigned reps=0;reps<=5;++reps)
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
    std::printf("00f27060_TEST PASS %u insertions and 4096 virtual deletions\n",cases);return 0;
}
