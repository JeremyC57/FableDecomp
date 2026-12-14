#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CDEFCLASSBASE_CTOR_SUBDEF_FRIEND
#ifdef FABLE_TEST_OVERFLOW_OWNER
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#else
#define FABLE_RETAIL_PASS22_SCOREBOARD_ORIGINAL_OVERFLOW_SCOPE
#endif
#define FABLE_RETAIL_STLP_FALSE_TAG_POD

#define FABLE_RETAIL_CHEROSOULSCREATUREDEF_TRANSFER_AND_SIZE
#define FABLE_RETAIL_CHEROSOULSCREATUREDEF_COPY
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
// Leaf: ?_M_fill_insert@?$vector@VCHeroSoulsCreatureDef@@V?$allocator@VCHeroSoulsCreatureDef@@@std@@@std@@QAEXPAVCHeroSoulsCreatureDef@@IABV3@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_DECL_ONLY
#define FABLE_RETAIL_CHEROSOULSCREATUREDEF_OPERATOR_ASSIGN

#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_NAMED_SUBCOMPONENTS_DECL_ONLY_PASS33
#include "engine/CHeroSoulsCreatureDef.h"
struct StreamFixture;
#define private private: friend struct StreamFixture; private
#include "engine/CDataInputStream.h"
#undef private
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistContext.h"
#include "engine/CPersistContext_TransferableVectorOfSubComponents.h"
#include <cstring>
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
inline CHeroSoulsCreatureDef::CHeroSoulsCreatureDef():NumCreatures(0) {GlobalIndex=0;PDefManager=0;Setup=Template=DefaultValsApplied=0;}
inline CHeroSoulsCreatureDef& CHeroSoulsCreatureDef::operator=(const CHeroSoulsCreatureDef& x) {
    GlobalIndex=x.GlobalIndex; NumCreatures=x.NumCreatures;return *this;
}
static int transfers;
inline CHeroSoulsCreatureDef::~CHeroSoulsCreatureDef() {}
inline void CHeroSoulsCreatureDef::Transfer(CPersistContext&) { assert(!NumCreatures); NumCreatures=++transfers; }
inline void CHeroSoulsCreatureDef::Copy(const CDefClassBase*) {std::abort();}
inline unsigned long CHeroSoulsCreatureDef::GetSizeofClass() {return sizeof(Element);}
#if defined(FABLE_TEST_HERO_CHAIN) && !defined(FABLE_TEST_HERO_ORIGINALS)
namespace std {
template<> inline Element* FABLE_FASTCALL uninitialized_fill_n<Element*,unsigned int,Element>(Element* p,unsigned int n,const Element& x) {
    while(n--) {new(p) Element(x);++p;} return p;
}
}
#endif
template<class T> void require(T address) { assert(address!=0); }
struct BaseFixture : CSubDefClassBase {
    BaseFixture(const CSubDefClassBase& x) : CSubDefClassBase(x) {}
    virtual void Transfer(CPersistContext&) { std::abort(); }
    virtual void Copy(const CDefClassBase*) { std::abort(); }
    virtual unsigned long GetSizeofClass() {return sizeof(BaseFixture);}
};


static int crcs,loads,writes,texts,changes;
static long length;
#ifndef FABLE_TEST_HERO_CHAIN
template<> inline void Storage::resize(unsigned int size,const Element& value) {
    assert(size==length && !value.NumCreatures && empty());
    ++changes;
    _M_start=static_cast<Element*>(::operator new(sizeof(Element)*(size+1)));
    _M_finish=_M_start;
    _M_end_of_storage._M_data=_M_start+size+1;
    for(unsigned int i=0;i<size;++i) {
        new(_M_finish) Element;
        _M_finish->NumCreatures=0;
        ++_M_finish;
    }
}
#endif
inline void CPersistContext::CheckCRC(const char* name) { assert(!strcmp(name,"Creatures")); ++crcs; }
inline void CDataOutputStream::WriteSLONG(long n) { assert(crcs==1 && n==length); ++writes; }
inline void CDataInputStream::ReadWithSrcChunkOverflow(unsigned char* output,long bytes) {
    assert(bytes==sizeof(long) && crcs==1); memcpy(output,&length,bytes); ++loads;
}
inline void CPersistContext::TransferVectorOfSubComponentsLoadText(const char* name,
    CPersistContext_TransferableVectorOfSubComponentsGenericType& item) {
    assert(crcs==1 && !strcmp(name,"Creatures") && !item.Size());
    ++texts;
    item.Resize(length);
    assert(item.Size()==length);
    for(long i=0;i<length;++i) {
        item.SetDefaultValsApplied(i,(i&1)!=0);
        assert(item.AreDefaultValsApplied(i)==((i&1)!=0));
        item.Transfer(*this,i);
    }
}
struct Context : CPersistContext {
    void setup(int mode,CMemoryDataInputStream* input,CDataOutputStream* output) {
        Mode=static_cast<EMode>(mode); PLoadStream=input; PSaveStream=output;
    }
    static void requireSymbols() {
        require(&Context::CheckCRC);
        require(&Context::TransferVectorOfSubComponentsLoadText);
    }
};
struct StreamFixture {
    static void prepare(CDataInputStream& stream,bool direct) {
        stream.StreamSize=sizeof(length);
        stream.SourceChunkBytesRemaining=direct ? sizeof(length) : 0;
        stream.CurrentSourcePtr=reinterpret_cast<const unsigned char*>(&length);
    }
    static void forceRead() { require(&CDataInputStream::ReadWithSrcChunkOverflow); }
};
int main() {
    StreamFixture::forceRead();
#ifdef FABLE_TEST_HERO_CHAIN
    require(&CHeroSoulsCreatureDef::operator=);
#ifndef FABLE_TEST_HERO_ORIGINALS
    require(&std::uninitialized_fill_n<Element*,unsigned int,Element>);
#endif
#endif
    Context::requireSymbols();
    require(&CDataOutputStream::WriteSLONG);
    {
        Element sample;
        sample.GlobalIndex=0;
        BaseFixture base(sample);
        { CCharString copied(sample.CreatureType); assert(live==3); }
        assert(live==2);
    }
    assert(!live);
    union { double alignment; unsigned char buffer[sizeof(Context)]; } state;
    union { double alignment; unsigned char buffer[sizeof(CMemoryDataInputStream)]; } input;
    union { double alignment; unsigned char buffer[sizeof(CDataOutputStream)]; } output;
    Context* context=reinterpret_cast<Context*>(state.buffer);
    for(int i=0;i<4096;++i) {
        memset(&state,0,sizeof(state)); memset(&input,0,sizeof(input)); memset(&output,0,sizeof(output));
        int mode=i%4;
        if(mode) ++mode;
        length=(i/4)%32;
        context->setup(mode,reinterpret_cast<CMemoryDataInputStream*>(input.buffer),reinterpret_cast<CDataOutputStream*>(output.buffer));
        bool direct=(i&128)!=0;
        StreamFixture::prepare(*reinterpret_cast<CMemoryDataInputStream*>(input.buffer),direct);
        crcs=loads=writes=texts=changes=transfers=0;
        {
            Storage items;
            if(mode>=3) items.resize(length,Element());
            context->TransferVectorOfSubComponents("Creatures",items);
            assert(items.size()==length && transfers==length && crcs==1);
            for(int j=0;j<length;++j) assert(items[j].NumCreatures==j+1);
#ifndef FABLE_TEST_HERO_CHAIN
            assert(changes==1);
#endif
            assert(loads==int(mode==2 && !direct) && writes==int(mode==3) && texts==int(mode==0));
        }
        assert(!live);
    }
    printf("00f274d0_TEST PASS 4096 named creature transfers\n");
}
