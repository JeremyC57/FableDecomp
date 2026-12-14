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
#define FABLE_RETAIL_DRAW_MELEE_CTOR_PASS33
#define FABLE_RETAIL_NPLAYERGUI_CDRAWMELEEACTIONBUTTONEFFECTS_HP24
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CIntelligentPointer.h"
#include "engine/NPlayerGui_CDrawMeleeActionButtonEffects.h"

#include "engine/CPlayerGui.h"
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
void NPlayerGui::CDrawMeleeActionButtonEffects::ClearPrimitivesIfNecessary(){cleared=2;}
#ifndef FABLE_TEST_REAL_POINTERS
template<> void Draws::push_back(CDrawBase* const& value){
    assert(!registered && registration==this);
    registered=value;
}
CDrawBase::CDrawBase(CPlayerGui& gui,Draws& illustrators)
    : PlayerGui(gui), PlayerManager(*gui.PlayerManager), World(*gui.World),
      Component(*gui.Component), Bank(*gui.Graphics), Drawing(false){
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

template<> void Handles::resize(unsigned n){
    assert(images==1 && !coords && n==1);
    ++coords;
    allocate(*this,n);
}
typedef NPlayerGui::CDrawMeleeActionButtonEffects Subject;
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
        assert(images==1 && coords==1 && active==3);
        assert(word(memory.bytes,32)-word(memory.bytes,28)==sizeof(CEnginePrimitiveHandle));
        assert(word(memory.bytes,36)==word(memory.bytes,32));
        assert(!word(reinterpret_cast<const unsigned char*>(word(memory.bytes,28)),4));
        assert(word(memory.bytes,44)-word(memory.bytes,40)==sizeof(Effect)*3);
        assert(word(memory.bytes,48)==word(memory.bytes,44));
        assert(word(memory.bytes,52)==~0u && word(memory.bytes,56)==~0u);
        assert(word(memory.bytes,60)==~0u && !word(memory.bytes,64) && !word(memory.bytes,68));
#ifdef FABLE_TEST_REAL_POINTERS
        assert(list.size()==1 && list[0]==base);
#endif
        base->ClearPrimitivesIfNecessary();
        assert(cleared==2);
        base->ClearPrimitives();
        assert(cleared==4);
        p->~Subject();
        assert(!active);
        for(int guard=0;guard<8;++guard)assert(memory.bytes[sizeof(Subject)+guard]==0xa9);
    }
    puts("00654258_TEST PASS 4096 GUI registrations");
    return 0;
}
