#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#define FABLE_RETAIL_CFADEINFADEOUTBASE_HP26_CTOR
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
#define FABLE_RETAIL_QUICK_ACCESS_CONSTRUCTION_PASS33
#ifdef FABLE_TEST_REAL_POINTERS
#define FABLE_RETAIL_STLP_VECTOR_N_OUTOFLINE
#endif
#include "engine/CActionInputControl.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CPlayerGui.h"
#include "engine/NPlayerGui_CDrawQuickAccessIconsPC.h"

using namespace NPlayerGui;
typedef std::vector<CDrawBase*> Draws;
typedef CIntelligentPointer<NParticleEngine::CParticleEmitter> Effect;
typedef std::vector<Effect> EffectsList;
typedef std::vector<C2DCoordI> Points;
typedef std::vector<CEnginePrimitiveHandle> Handles;
static CDrawBase* registered;
static Draws* registration;
static unsigned cleared,active,flashes,images,coords;

CBaseClass::CBaseClass(){}
CBaseClass::~CBaseClass(){}
CBaseIntelligentPointer::CBaseIntelligentPointer():PData(0){++active;}
CBaseIntelligentPointer::~CBaseIntelligentPointer(){assert(!PData && active);--active;}
CFadeInFadeOutBase::CFadeInFadeOutBase(){++flashes;}
void CDrawBase::ClearPrimitivesIfNecessary(){cleared=1;}
void CDrawBase::ClearPrimitives(){cleared=4;}
void NPlayerGui::CDrawQuickAccessIcons::ClearPrimitivesIfNecessary(){cleared=2;}
void NPlayerGui::CDrawQuickAccessIcons::Draw(const CEnginePrimitivePrepareInfo&){abort();}
void NPlayerGui::CDrawQuickAccessIconsPC::ClearPrimitivesIfNecessary(){cleared=3;}
void NPlayerGui::CDrawQuickAccessIconsPC::Draw(const CEnginePrimitivePrepareInfo&){abort();}

#ifdef FABLE_TEST_REAL_POINTERS

template<> void Draws::_M_insert_overflow(CDrawBase** pos,CDrawBase* const& value,
                                         const std::__true_type&,unsigned n,bool atEnd){
    assert(atEnd && n==1 && pos==end());
    assert(!registered && registration==this);
    registered=value;
    unsigned length=size();
    CDrawBase** block=static_cast<CDrawBase**>(malloc(8*(length+1)));
    if(length)memcpy(block,begin(),length*4);
    free(begin());
    block[length]=value;
    CDrawBase** bounds[3]={block,block+length+1,block+2*(length+1)};
    memcpy(this,bounds,sizeof(bounds));
}
#else
template<> void Draws::push_back(CDrawBase* const& value){
    assert(!registered && registration==this);
    registered=value;
}
#endif
template<class T> void allocate(std::vector<T>& values,unsigned n){
    assert(n==13 && !values.size());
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
#ifdef FABLE_TEST_REAL_POINTERS
template<> void Points::_M_fill_insert(C2DCoordI* pos,unsigned n,const C2DCoordI&){
    assert(!pos && images==1 && !coords);
    allocate(*this,n);
    ++coords;
}
#else
template<> void Points::resize(unsigned n,const C2DCoordI&){
    assert(images==1 && !coords);
    allocate(*this,n);
    ++coords;
}

CDrawBase::CDrawBase(CPlayerGui& gui,Draws& illustrators)
    : PlayerGui(gui), PlayerManager(*gui.PlayerManager), World(*gui.World),
      Component(*gui.Component), Bank(*gui.Graphics), Drawing(false){
    illustrators.push_back(this);
}

NPlayerGui::CDrawQuickAccessIcons::CDrawQuickAccessIcons(CPlayerGui& gui, Draws& list)
    : CDrawBase(gui,list){}
#endif
typedef NPlayerGui::CDrawQuickAccessIconsPC Subject;
static unsigned word(const unsigned char* ptr,int i){
    unsigned val;
    memcpy(&val,ptr+i,4);
    return val;
}
int main(){
#ifndef FABLE_TEST_REAL_POINTERS
    {Handles h(2u);assert(h.size()==2);}
#endif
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
        assert(registered==base && !base->IsDrawing());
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
        assert(cleared==3);
        base->ClearPrimitives();
        assert(cleared==4);
#ifdef FABLE_TEST_REAL_POINTERS

        assert(flashes==1 && images==1 && coords==1 && active==13);
        assert(!word(memory.bytes,40) && word(memory.bytes,44)==~0u);
        assert(!word(memory.bytes,48) && !memory.bytes[52] && !memory.bytes[53]);
        assert(!word(memory.bytes,56) && !word(memory.bytes,60));
        assert(!word(memory.bytes,96));
        for(int j=100;j<124;j+=4)assert(!word(memory.bytes,j));
        assert(word(memory.bytes,128)-word(memory.bytes,124)==13*sizeof(Effect));
        assert(word(memory.bytes,140)-word(memory.bytes,136)==13*sizeof(C2DCoordI));
#endif

        assert(word(memory.bytes,152)-word(memory.bytes,148)==2*sizeof(CEnginePrimitiveHandle));
        const unsigned char* handles=reinterpret_cast<const unsigned char*>(word(memory.bytes,148));
        assert(word(handles,0)==word(handles,8) && !word(handles,4) && !word(handles,12));
        p->~Subject();
        assert(!active);
        for(int guard=0;guard<8;++guard)assert(memory.bytes[sizeof(Subject)+guard]==0xa9);
    }
    puts("00657d60_TEST PASS 4096 GUI registrations");
    return 0;
}
