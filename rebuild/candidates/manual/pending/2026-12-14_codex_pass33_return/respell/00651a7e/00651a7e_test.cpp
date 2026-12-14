#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_PROJECTILE_COUNTED_DTOR_PASS30
#define FABLE_RETAIL_PROJECTILE_COUNTED_RELEASE_PASS30
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_FORCEINLINE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_FORCEINLINE
#define FABLE_RETAIL_MORPHING_SPRITE_DRAW_PASS29
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_CLEAR_FORCEINLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_ORIGINAL_REFERENCES
#define FABLE_RETAIL_NPLAYERGUI_CURSOR_ORIGINAL_DECLARATIONS_PASS22
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_PEEKGUIDEF
#define FABLE_RETAIL_CPLAYERGUIDEF_CLASS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NPLAYERGUI_CDRAWABILITYBUTTONS_PASS23
#define FABLE_RETAIL_NPLAYERGUI_CDRAWABILITYBUTTONS_IMPLICIT_DTOR
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#ifdef FABLE_TEST_REAL_POINTERS
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#endif
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CPlayerGui.h"
#include "engine/CPlayerGuiDef.h"
enum EEngine2DLayer;
#include "engine/NPlayerGui_CDrawAbilityButtons.h"

#include "engine/CIntelligentPointer.h"
using namespace NPlayerGui;
typedef std::vector<CDrawBase*> Draws;
typedef CIntelligentPointer<NParticleEngine::CParticleEmitter> Effect;
typedef std::vector<Effect> EffectsList;
typedef std::vector<CEnginePrimitiveHandle> Handles;
static CDrawBase* registered;
static Draws* registration;
static unsigned cleared,active,flashes,images,coords;

CBaseClass::CBaseClass(){}
CBaseClass::~CBaseClass(){}
CBaseIntelligentPointer::CBaseIntelligentPointer():PData(0){++active;}
CBaseIntelligentPointer::~CBaseIntelligentPointer(){assert(!PData && active);--active;}
void CDrawBase::ClearPrimitivesIfNecessary(){cleared=1;}
void CDrawBase::ClearPrimitives(){cleared=4;}
void NPlayerGui::CDrawAbilityButtons::ClearPrimitivesIfNecessary(){cleared=2;}

void NPlayerGui::CDrawAbilityButtons::Draw(const CEnginePrimitivePrepareInfo&){abort();}
long NPlayerGui::CDrawAbilityButtons::GetAssignableSpecialMoveIndexForButtonDef(const CAbilityButtonGuiDef&)const{abort();return 0;}
void NPlayerGui::CDrawAbilityButtons::DrawAbilityList(const CEnginePrimitivePrepareInfo&,float){abort();}
#ifndef FABLE_TEST_REAL_POINTERS
void NPlayerGui::CDrawAbilityButtons::GetAbilityButtonMapping(std::vector<long>&){abort();}
#endif
#ifndef FABLE_TEST_REAL_POINTERS
void NPlayerGui::CDrawAbilityButtons::GetAbilityPositionMapping(std::vector<long>&){abort();}
#endif
#ifndef FABLE_TEST_REAL_POINTERS
void NPlayerGui::CDrawAbilityButtons::DrawExpressionList(const CEnginePrimitivePrepareInfo&,float){abort();}
#endif
#ifndef FABLE_TEST_REAL_POINTERS
void NPlayerGui::CDrawAbilityButtons::DrawExpressionButton(const CEnginePrimitivePrepareInfo&,std::vector<CDefPointer<const CExpressionDef> >&,long,long,long,float){abort();}
#endif
static union {double align; unsigned char image[sizeof(CPlayerGuiDef)];} def;
static unsigned peeks;
const CPlayerGuiDef& __fastcall CPlayerGui::PeekGuiDef(){
    ++peeks;
    return *reinterpret_cast<const CPlayerGuiDef*>(def.image);
}
#ifndef FABLE_TEST_REAL_POINTERS
template<> void Draws::push_back(CDrawBase* const& value){
    assert(!registered && registration==this);
    registered=value;
}

template<class T> T& ref(CPlayerGui& gui,unsigned offset){
    T* ptr;
    memcpy(&ptr,reinterpret_cast<unsigned char*>(&gui)+offset,4);
    return *ptr;
}
CDrawBase::CDrawBase(CPlayerGui& gui,Draws& illustrators)
    : PlayerGui(gui), PlayerManager(ref<CPlayerManager>(gui,8)), World(ref<CWorld>(gui,4)),
      Component(ref<CMainGameComponent>(gui,16)), Bank(ref<CGraphicDataBank>(gui,20)), Drawing(false){
    illustrators.push_back(this);
}
#endif
template<class T> void allocate(std::vector<T>& values,unsigned n){
    assert(!values.size());
    if(!n)return;
    T* start=static_cast<T*>(malloc(n*sizeof(T)));
    for(unsigned i=0;i<n;++i)new(start+i) T();
    T* fields[3]={start,start+n,start+n};
    memcpy(&values,fields,sizeof(fields));
}
template<> void EffectsList::resize(unsigned count){
    assert(!images && !coords);
    allocate(*this,count);
    ++images;
}

#ifndef FABLE_TEST_REAL_POINTERS
template long* std::vector<long>::erase(long*,long*);
template<> void std::vector<long>::push_back(const long& value){
    unsigned n=size();
    long* p=static_cast<long*>(malloc((n+1)*sizeof(long)));
    if(n)memcpy(p,begin(),n*sizeof(long));
    p[n]=value;
    free(begin());
    long* bounds[3]={p,p+n+1,p+n+1};
    memcpy(this,bounds,sizeof(bounds));
}
#endif
typedef NPlayerGui::CDrawAbilityButtons Panel;
typedef std::vector<CDefPointer<const CExpressionDef> > Expressions;
struct Subject : Panel {
    Subject(CPlayerGui& gui, Draws& list) : Panel(gui,list){}
    using Panel::GetAbilityButtonMapping;
    using Panel::GetAbilityPositionMapping;
    using Panel::DrawExpressionList;
    using Panel::DrawExpressionButton;
};
static void verifyHooks(Subject* p,unsigned trial){
    union {double align; unsigned char image[116];} info;
    memset(info.image,trial,sizeof(info.image));
    const CEnginePrimitivePrepareInfo& pi=*reinterpret_cast<const CEnginePrimitivePrepareInfo*>(info.image);
    Expressions expressions;
    std::vector<long> keys;
    for(unsigned i=0;i<trial%9;++i)keys.push_back(i+9);
    unsigned char before[sizeof(Subject)];
    memcpy(before,p,sizeof(before));

#ifdef FABLE_TEST_REAL_POINTERS
    p->GetAbilityButtonMapping(keys);
    assert(keys.size()==3 && keys[0]==2 && keys[1]==3 && keys[2]==1);
#endif
#ifdef FABLE_TEST_REAL_POINTERS
    p->GetAbilityPositionMapping(keys);
    assert(keys.size()==3 && keys[0]==3 && keys[1]==1 && keys[2]==2);
#endif
#ifdef FABLE_TEST_REAL_POINTERS
    p->DrawExpressionList(pi,trial*0.125f);
#endif
#ifdef FABLE_TEST_REAL_POINTERS
    p->DrawExpressionButton(pi,expressions,trial,-3,99,trial*0.25f);
#endif
    assert(!memcmp(before,p,sizeof(before)));
    for(int j=0;j<116;++j)assert(info.image[j]==(unsigned char)trial);
    assert(!expressions.size());
}
static unsigned word(const unsigned char* ptr,int i){
    unsigned val;
    memcpy(&val,ptr+i,4);
    return val;
}
int main(){
    union { double align; unsigned char bytes[sizeof(Subject)+8]; } memory;
    union { double align; unsigned char bytes[sizeof(CPlayerGui)]; } info;
    CPlayerGui* gui=reinterpret_cast<CPlayerGui*>(info.bytes);
    for(unsigned trial=0;trial<4096;++trial){
        Draws list;
        registration=&list;
        memset(memory.bytes,0xa9,sizeof(memory.bytes));
        memset(info.bytes,0,sizeof(info.bytes));
        for(unsigned i=1;i<=5;++i){
            void* p=info.bytes+32+(i*53+trial*11)%95*4;
            memcpy(info.bytes+4*i,&p,4);
        }
        flashes=images=coords=cleared=0;
        registered=0;
        peeks=0;
        unsigned count=trial%23;
        CAbilityButtonGuiDef* buffer=static_cast<CAbilityButtonGuiDef*>(malloc(25*sizeof(CAbilityButtonGuiDef)));
        CAbilityButtonGuiDef* bounds[3]={buffer,buffer+count,buffer+25};
        memcpy(def.image+0x7fc,bounds,sizeof(bounds));
        Subject* p=new(memory.bytes) Subject(*gui,list);
        CDrawBase* base=p;
        assert(!base->IsDrawing());
#ifndef FABLE_TEST_REAL_POINTERS
        assert(registered==base);
#endif
        assert(word(memory.bytes,4)==reinterpret_cast<unsigned>(gui));
        assert(word(memory.bytes,8)==word(info.bytes,8));
        assert(word(memory.bytes,12)==word(info.bytes,4));
        assert(word(memory.bytes,16)==word(info.bytes,16));
        assert(word(memory.bytes,20)==word(info.bytes,20));
        assert(!word(memory.bytes,28) && !word(memory.bytes,32) && !word(memory.bytes,36));
#ifdef FABLE_TEST_REAL_POINTERS
        assert(list.size()==1 && list[0]==base);
#endif
        base->ClearPrimitivesIfNecessary();
        assert(cleared==2);
        base->ClearPrimitives();
        assert(cleared==4);
        assert(peeks==1 && images==1 && active==count);
        assert(word(memory.bytes,40)==3);
        assert(word(memory.bytes,44)==word(memory.bytes,52));
        assert(!word(memory.bytes,48) && !word(memory.bytes,56));
        assert(!word(memory.bytes,60) && !word(memory.bytes,64) && !word(memory.bytes,68));
        assert(word(memory.bytes,76)-word(memory.bytes,72)==count*sizeof(Effect));
        assert(word(memory.bytes,80)==word(memory.bytes,76));
        for(int i=0;i<3;++i)assert(word(def.image,0x7fc+i*4)==reinterpret_cast<unsigned>(bounds[i]));
#ifdef FABLE_TEST_REAL_POINTERS
        verifyHooks(p,trial);
#endif
        p->~Subject();
        free(buffer);
        assert(!active);
        for(int guard=0;guard<8;++guard)assert(memory.bytes[sizeof(Subject)+guard]==0xa9);
    }
    puts("00651a7e_TEST PASS 4096 GUI registrations");
    return 0;
}
