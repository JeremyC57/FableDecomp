#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_FOR_EACH_BODY
#define FABLE_RETAIL_C2DBOXF_CORNERS
#define FABLE_RETAIL_C2DBOXF_CLOCK_CORNERS_OWNER_PASS30
#define FABLE_RETAIL_C2DBOXF_EXTENT_NAMED
#define FABLE_RETAIL_CPLAYERGUI_QUEST_DRAW
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COPY_FORCEINLINE_PASS26
// 0064822A NPlayerGui::CDrawCombatMultiplier::Draw
// Leaf: ?Draw@CDrawCombatMultiplier@NPlayerGui@@QAEXABVCEnginePrimitivePrepareInfo@@@Z
// Flags: /O1 /Oy-
#define FABLE_RETAIL_CENGINEPRIMITIVE_ID_CTOR
#define FABLE_RETAIL_CENGINEPRIMITIVE2DSPRITE_CRIME_CTOR
#define FABLE_RETAIL_C2DBOXF_COPY
#define FABLE_RETAIL_CVECTORMAP_CONST_LOWERBOUND_SPEED_OWNER_PASS27
#define FABLE_RETAIL_C2DBOXF_EXTENTS_OWNER_SPEED_PASS26
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_CTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_VSLOTS
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_ORIGINAL_REFERENCES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_SETASDRAWING
#define FABLE_RETAIL_NPLAYERGUI_GFTOSCREEN_BOX_PASS23
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_C2DBOXF_EXTENTS
#define FABLE_RETAIL_C2DBOXF_EXTENTS_BODY_PASS26
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CENGINEPRIMITIVE2DSPRITE_ENUM_CTORS
#define FABLE_RETAIL_CENGINEPRIMITIVE2DSPRITE_ENUM_INCLUDE_PASS23
#define FABLE_RETAIL_CENGINEPRIMITIVEPREPAREINFO
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CPARTICLEEMITTER
#define FABLE_RETAIL_CPARTICLEEMITTER_KILL
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_CTOR
#define FABLE_RETAIL_CPARTICLEEMITTERMANAGER_CREATE2D
#define FABLE_RETAIL_CPARTICLEEMITTERMANAGER_BULLETTIME_PASS23
#define FABLE_RETAIL_CGRAPHICDATABANK_GRAPHICSIZE
#define FABLE_RETAIL_CGRAPHICDATABANK_FRAMESIZE
#define FABLE_RETAIL_CPLAYERGUIDEF_CLASS
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_PEEKGUIDEF
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_COMPONENT_QUERY_PASS27
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_NOINLINE

#define FABLE_RETAIL_HUD_COMBAT_MULTIPLIER_PASS30
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_CLEAR_DECL_ONLY
#define FABLE_RETAIL_STLP_MEM_FUN_REF_ORIGINAL_PASS22

#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_CTCHEROEXPERIENCE_FRACTIONCOMPLETE
#define FABLE_RETAIL_CPLAYERGUI_DRAWTEXT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_MAINFONT
#define FABLE_RETAIL_CFONTBANK
#define FABLE_RETAIL_CFONTBANK_STRING_HELPERS
#define FABLE_RETAIL_GFINTTOWIDESTRING_DECL_ONLY_PASS29
#define FABLE_RETAIL_SUBTITLE_TEXT_DRAW_PASS29
#define FABLE_RETAIL_DRAW_BUTTON_TEXT_PASS29
#include "engine/CEnginePrimitive2DSprite.h"
#include "engine/CEnginePrimitive2DClockSprite.h"
#include "engine/CEnginePrimitivePrepareInfo.h"
#include "engine/CIEngine.h"
#include "engine/NPlayerGui_CDrawCombatMultiplier.h"
#include "engine/NPlayerGui_Graphics.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerGui.h"
#include "engine/CPlayerGuiDef.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CTCHeroExperience.h"
#include "engine/ThingAlive.h"
#include "engine/CGraphicDataBank.h"
#include "engine/CFontBank.h"
#include "engine/CMainGameComponent.h"
#include "engine/GFIntToWideString.h"
#include "engine/SubtitleDrawGlobals.h"
#include "stlport/fable_algorithm.h"





#include <new>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

namespace {
void check(bool ok,int line) { if(!ok) { printf("combat HUD assertion on line %d\n",line); exit(1); } }
#define CHECK(value) check((value),__LINE__)
template<class T> union Storage {
    double alignment;
    unsigned char bytes[sizeof(T)];
    T& get() { return *reinterpret_cast<T*>(bytes); }
};
Storage<CThingPlayerCreature> hero;
Storage<CTCHeroExperience> experience;
Storage<CPlayerGuiDef> definition;
Storage<CPlayerGui> gui;
Storage<CMainGameComponent> component;
Storage<CGraphicDataBank> bank;
Storage<CFontBank> font;
Storage<CIEngine> engine;
unsigned long players[16],player[16],world[16];
void* engine_slots[24];
void* bank_slots[23];
CEnginePrimitiveHandle* first_handle;
bool* is_drawing;
bool in_draw,has_component;
int life,clears,submitted,drawn_text,gains,frames,strings,converted;
long multiplier,locks;
float portion;
unsigned char alpha;
std::pair<ETCInterfaceType,CTCBase*> map_entry[1];

struct HudCalls {
    void submit(CEnginePrimitiveHandle& handle,const CEnginePrimitive& primitive,unsigned long flags) {
        CHECK(this==static_cast<const void*>(engine.bytes));
        CHECK(&handle==first_handle+submitted && flags==0xc0);
        const long phase=submitted-locks;
        int x=16+2*locks,y=20+4*locks;
        if(phase==1) {
            const CEnginePrimitive2DClockSprite& clock=static_cast<const CEnginePrimitive2DClockSprite&>(primitive);
            CHECK(clock.Layer==ENGINE_2D_LAYER_3 && clock.BankIndex==208 && clock.BankIndex2==209);
            CHECK(clock.AngleStart==portion && clock.AngleEnd==portion && clock.Colour.R==0 && clock.Colour2.R==255);
            CHECK(clock.Colour.A==alpha && clock.Colour2.A==alpha && clock.ClipBox.TLX==x+5 && clock.ClipBox.TLY==y+8);
        } else {
            const CEnginePrimitive2DSprite& s=static_cast<const CEnginePrimitive2DSprite&>(primitive);
            const int relative_x[]={6,5,11,13,30};
            const int relative_y[]={7,8,12,14,14};
            const int layers[]={ENGINE_2D_LAYER_2,ENGINE_2D_LAYER_3,ENGINE_2D_LAYER_1,ENGINE_2D_LAYER_4,ENGINE_2D_LAYER_4};
            CHECK(s.Layer==(phase<0?ENGINE_2D_LAYER_7-submitted%4:layers[phase]));
            CHECK(s.BankIndex==(unsigned)(phase<0?100+submitted:phase==0?100+locks:phase==2?210:phase==3?211:212));
            CHECK(s.ClipBox.TLX==(phase<0?16+submitted*2:x+relative_x[phase]));
            CHECK(s.ClipBox.TLY==(phase<0?20+submitted*4:y+relative_y[phase]));
            CHECK(s.Colour.R==255 && s.Colour.G==255 && s.Colour.B==255 && s.Colour.A==alpha);
            CHECK(s.Flags==(phase>=3?2u:0u) && s.ClipBoxIsPos==(phase!=3));
            if(phase==3) CHECK(s.ClipBox.BRX-s.ClipBox.TLX==17.0f && s.ClipBox.BRY-s.ClipBox.TLY==7.0f);
        }
        ++submitted;
    }
    unsigned long height(unsigned long graphic,unsigned long frame) const {
        CHECK(this==static_cast<const void*>(bank.bytes) && graphic==211 && frame==0 && ++frames==1);
        return 7;
    }
};
template<class M> void install(void** slot,M method) {
    CHECK(sizeof(method)==sizeof(void*)); memcpy(slot,&method,sizeof(void*));
}
void bind() {
    void* table=engine_slots; memcpy(engine.bytes,&table,sizeof(table));
    table=bank_slots; memcpy(bank.bytes,&table,sizeof(table));
    install(engine_slots+23,&HudCalls::submit); install(bank_slots+22,&HudCalls::height);
    void* body=&font.get(); memcpy(component.bytes+0x1614c,&body,sizeof(body));
    map_entry[0].first=TCI_HERO_EXPERIENCE;
    map_entry[0].second=reinterpret_cast<CTCBase*>(experience.bytes);
    std::pair<ETCInterfaceType,CTCBase*>* bounds[]={map_entry,map_entry+1,map_entry+1};
    memcpy(hero.bytes+0x44,bounds,sizeof(bounds));
}
}
const float DELTA_NOTIONAL_ZERO=0.0001f;
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CWideString::CWideString() : PStringData(0) { ++strings; }
CWideString::CWideString(const CWideString&) : PStringData(0) { ++strings; }
CWideString::~CWideString() { CHECK(strings>0); --strings; }
CWideString FABLE_FASTCALL GFIntToWideString(long v) { CHECK(v==multiplier); ++converted; return CWideString(); }
void FABLE_FASTCALL GFACoordToVCoord(const C2DVector& pos,C2DVector& result) { result=pos; }
const CPlayerGuiDef& FABLE_FASTCALL CPlayerGui::PeekGuiDef() { return definition.get(); }
CPlayer& CPlayerManager::GetMainPlayer() { CHECK(this==static_cast<const void*>(players)); return *reinterpret_cast<CPlayer*>(player); }
CThingPlayerCreature* CPlayer::GetPControlledCreature() const {
    CHECK(this==static_cast<const void*>(player)); return life?&hero.get():0;
}
template<> bool std::bitset<274>::test(size_t bit)const {
    CHECK(bit==TCI_HERO_EXPERIENCE && this==static_cast<const void*>(hero.bytes+0x20)); return has_component;
}
long CTCHeroExperience::GetExperienceMultiplierFallbackIndex() const { CHECK(this==&experience.get()); return locks; }
long CTCHeroExperience::GetExperiencePickUpMultiplier() const { CHECK(this==&experience.get()); ++gains; return multiplier; }
float CTCHeroExperience::GetExperiencePickupMultiplierCurrentLevelFractionComplete() const { CHECK(this==&experience.get()); return portion; }
void CPlayerGui::Draw2DText(const C2DVector& pos,const CWideString&,const CFontBank& f,const CRGBColour& colour,float scale,EEngine2DLayer layer,bool snap) {
    CHECK(this==&gui.get() && &f==&font.get() && pos.X==16+2*locks+4 && pos.Y==20+4*locks+1);
    CHECK(colour.R==255 && colour.G==255 && colour.B==255 && colour.A==alpha);
    CHECK(scale==0.85f && layer==ENGINE_2D_LAYER_2 && !snap && ++drawn_text==1 && strings==1);
}
float CFontBank::GetStringWidth(const CWideString&) const { CHECK(this==&font.get() && strings==1); return 12; }
void CEnginePrimitiveHandle::Clear() {
    if(in_draw) { CHECK(this==first_handle+clears); ++clears; }
}
namespace std {
typedef mem_fun_ref_t<void,CEnginePrimitiveHandle> HandleOperation;
template HandleOperation FABLE_FASTCALL for_each(CEnginePrimitiveHandle*,CEnginePrimitiveHandle*,HandleOperation);
template<> void vector<CEnginePrimitiveHandle>::_M_fill_insert(iterator where,size_type count,const CEnginePrimitiveHandle& value) {
    CHECK(where==end() && empty() && count==13);
    _M_start=_M_end_of_storage.allocate(count); _M_end_of_storage._M_data=_M_start+count;
    for(_M_finish=_M_start;_M_finish!=_M_end_of_storage._M_data;++_M_finish) _Construct(_M_finish,value);
}
}
NPlayerGui::CDrawBase::CDrawBase(CPlayerGui& owner,std::vector<CDrawBase*>&)
    : PlayerGui(owner),PlayerManager(*reinterpret_cast<CPlayerManager*>(players)),World(*reinterpret_cast<CWorld*>(world)),
      Component(component.get()),Bank(bank.get()),Drawing(false) { is_drawing=&Drawing; }
NPlayerGui::CDrawBase::~CDrawBase() {}
void NPlayerGui::CDrawBase::ClearPrimitives() { abort(); }
void NPlayerGui::CDrawBase::ClearPrimitivesIfNecessary() { abort(); }
NPlayerGui::CDrawCombatMultiplier::CDrawCombatMultiplier(CPlayerGui& owner,std::vector<CDrawBase*>& drawers) : CDrawBase(owner,drawers) {
    PrimitiveHandles.resize(13); first_handle=&PrimitiveHandles[0];
}
CInterpolationInfo::CInterpolationInfo(){Current.GTPredictedTimeSinceLastRenderFrame=Current.WFInterpolate=Last.GTPredictedTimeSinceLastRenderFrame=Last.WFInterpolate=PausedCurrent.GTPredictedTimeSinceLastRenderFrame=PausedCurrent.WFInterpolate=PausedLast.GTPredictedTimeSinceLastRenderFrame=PausedLast.WFInterpolate=BulletTimeCurrent.GTPredictedTimeSinceLastRenderFrame=BulletTimeCurrent.WFInterpolate=BulletTimeLast.GTPredictedTimeSinceLastRenderFrame=BulletTimeLast.WFInterpolate=0;WFServerCurrentTime=0;}
CEnginePrimitivePrepareInfo::CEnginePrimitivePrepareInfo(const CInterpolationInfo&i,CIEngine&e,bool edit,const CCamera&c):Interpolate(i),Engine(e),Edit2DEngine(edit),Camera(c){}
CEnginePrimitive2DSprite::CEnginePrimitive2DSprite(unsigned __int64 id,const C2DBoxF&b,EEngine2DLayer layer,unsigned long bank,unsigned long frame,EEnginePrimitiveBlendMode blend,EEngineInterpolationSet interp,float sa,float ea,unsigned char a,unsigned char r,unsigned char g,unsigned char blue,unsigned long flags,const C2DVector&u,const C2DVector&v)
 :CEnginePrimitive((EEnginePrimitiveType)34,id,interp),ClipBox(b),Layer(layer),BankIndex(bank),Frame(frame),StartAngle(sa),EndAngle(ea),BlendMode(blend),Colour(r,g,blue,a),ClipBoxIsPos(false),Flags(flags),Texture(0),UVOffsetsStart(u),UVOffsetsEnd(v){CHECK(id==0);}
int main() {
    bind();
    CPlayerGuiDef& def=definition.get();
    typedef std::vector<long> GraphicIDs;
    typedef std::vector<C2DVector> Coordinates;
    new (&def.CombatLockedGraphics) GraphicIDs;
    new (&def.CombatCountOffsets) Coordinates;
    for(long i=0;i<9;++i) def.CombatLockedGraphics.push_back(100+i);
    def.CombatCountOffsets.push_back(C2DVector(5,8));
    def.CombatPos=C2DVector(16,20); def.CombatLockedOffset=C2DVector(2,4);
    def.CombatCurrentOffset=C2DVector(6,7); def.CombatCurrentTextOffset=C2DVector(4,1);
    def.CombatRingBlackGraphic=208; def.CombatRingWhiteGraphic=209;
    def.CombatCrossGraphic=210; def.CombatCrossOffset=C2DVector(11,12);
    def.CombatMiddleGraphic=211; def.CombatMiddleOffset=C2DVector(13,14); def.CombatMiddleMinWidth=5;
    def.CombatEndGraphic=212;
    std::vector<NPlayerGui::CDrawBase*> drawers;
    NPlayerGui::CDrawCombatMultiplier hud(gui.get(),drawers);
    CInterpolationInfo interpolation; CCamera camera;
    CEnginePrimitivePrepareInfo info(interpolation,engine.get(),false,camera);
    const float fractions[]={-0.25f,0,0.0001f,0.5f};
    long cases=0;
    for(life=0;life<3;++life) for(int has=0;has<2;++has)
    for(locks=0;locks<=8;++locks) for(multiplier=1;multiplier<=3;++multiplier)
    for(int p=0;p<4;++p) for(int fade=0;fade<2;++fade) {
        hero.bytes[0x91]=life==1;
        has_component=has!=0; portion=fractions[p]; alpha=fade?127:255;
        const float global_alpha=fade?0.5f:1; memcpy(gui.bytes+0x2a0,&global_alpha,sizeof(global_alpha));
        *is_drawing=false; clears=submitted=drawn_text=gains=frames=converted=0;
        in_draw=true; hud.Draw(info); in_draw=false;
        const bool found=life==2 && has_component;
        const bool visible=found && (portion>0.0001f || multiplier>1);
        CHECK(clears==13 && gains==int(found) && *is_drawing==visible);
        CHECK(submitted==(visible?locks+5:0) && converted==(visible?2:0));
        CHECK(drawn_text==int(visible) && frames==int(visible) && strings==0);
        ++cases;
    }
    def.CombatCountOffsets.~Coordinates(); def.CombatLockedGraphics.~GraphicIDs();
    CHECK(cases==1296);
    puts("0064822a_TEST PASS");
    return 0;
}
