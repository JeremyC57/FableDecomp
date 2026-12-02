// Test of NPlayerGui::CDrawStamina::Draw @ 0x0064CCB3. The row text below (from its first #define) is pasted verbatim.
#define FABLE_RETAIL_HUD_STAMINA_PASS30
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
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_CLEAREFFECTS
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
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_OUTOFLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CFADEINFADEOUTBASE_DECLS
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
#define FABLE_RETAIL_CWORLD_UPDATEINPUT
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
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_STAMINA
#define FABLE_RETAIL_CTCHEROSTATS_MODIFYSTAMINA
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_NOINLINE

#include "engine/CEnginePrimitive2DSprite.h"
#include "engine/CEnginePrimitivePrepareInfo.h"
#include "engine/CIEngine.h"
#include "engine/NPlayerGui_CDrawStamina.h"
#include "engine/NPlayerGui_Graphics.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerGui.h"
#include "engine/CPlayerGuiDef.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CTCHeroStats.h"
#include "engine/ThingAlive.h"
#include "engine/CGraphicDataBank.h"
#include "engine/CParticleEmitter.h"
#include "engine/CParticleEmitterManager.h"
#include "engine/CWorld.h"

void NPlayerGui::CDrawStamina::Draw(const CEnginePrimitivePrepareInfo& info)
{
    const CThingPlayerCreature* phero = GetPlayer().GetPControlledCreature();
    if (IS_THING_ALIVE(phero)) {
        SetAsDrawing(true);
        const CPlayerGuiDef& gui_def = CPlayerGui::PeekGuiDef();
        const CTCHeroStats* ptc_hero_stats;
        phero->PeekTC(&ptc_hero_stats);
        if (PreviousStamina == -1) {
            PreviousStamina = ptc_hero_stats->GetStamina();
            PreviousMaxStamina = ptc_hero_stats->GetMaxStamina();
        }
        float stamina_as_percentage = (float)ptc_hero_stats->GetStamina() / ptc_hero_stats->GetMaxStamina();

        C2DVector stamina_pos = gui_def.HealthBarPos + gui_def.HealthBarStaminaOffset;
        CEnginePrimitive2DSprite stamina_sprite(
            0, GFToScreen(stamina_pos), ENGINE_2D_LAYER_4,
            gui_def.HealthBarStaminaGraphic, 0, ENGINE_PRIMITIVE_BLEND_ALPHA, ENGINE_INTERPOLATION_SET_0,
            0.0f, 0.0f, ScaleAlpha(255), 255, 255, 255, 0, C2DVector(0.0f, 0.0f), C2DVector(0.0f, 0.0f));
        info.Engine.SetPersistentPrimitive(PrimitiveHandles[0], stamina_sprite, 0xc0);
        C2DVector stamina_effect_pos = stamina_pos + gui_def.HealthBarStaminaEffectOffset;
        long base_stamina = ptc_hero_stats->GetStartingMaxStamina();

        long extra_stamina = ptc_hero_stats->GetMaxStamina() - base_stamina;
        const CGraphicDataBank& graphic_bank = Bank;
        C2DVector stamina_bar_position = gui_def.HealthBarPos + gui_def.HealthBarStaminaBackOffset;
        float health_stamina_middle_height = (float)graphic_bank.GetGraphicFrameHeight(gui_def.HealthBarMiddleGraphic, 0);
        float health_stamina_right_width = (float)graphic_bank.GetGraphicFrameWidth(gui_def.HealthBarRightGraphic, 0);
        stamina_bar_position += gui_def.HealthBarMiddleOffset;
        float health_stamina_middle_length = gui_def.HealthBarMiddleLength - health_stamina_right_width;
        float original_max_stamina = (float)base_stamina;
        float current_max_stamina = (float)ptc_hero_stats->GetMaxStamina();
        health_stamina_middle_length *= current_max_stamina / original_max_stamina;
        C2DBoxF health_stamina_middle_box(stamina_bar_position,
            C2DExtentsF(health_stamina_middle_length, health_stamina_middle_height));
        CEnginePrimitive2DSprite health_stamina_middle_sprite(
            0, GFToScreen(health_stamina_middle_box), ENGINE_2D_LAYER_7,
            gui_def.HealthBarMiddleGraphic, 0, ENGINE_PRIMITIVE_BLEND_ALPHA, ENGINE_INTERPOLATION_SET_0,
            0.0f, 0.0f, ScaleAlpha(255), 255, 255, 255, 2, C2DVector(0.0f, 0.0f), C2DVector(0.0f, 0.0f));
        info.Engine.SetPersistentPrimitive(PrimitiveHandles[2], health_stamina_middle_sprite, 0xc0);

        stamina_bar_position.X += health_stamina_middle_length;
        CEnginePrimitive2DSprite health_stamina_right_sprite(
            0, GFToScreen(stamina_bar_position),
            ENGINE_2D_LAYER_7, gui_def.HealthBarRightGraphic, 0, ENGINE_PRIMITIVE_BLEND_ALPHA, ENGINE_INTERPOLATION_SET_0,
            0.0f, 0.0f, ScaleAlpha(255), 255, 255, 255, 2, C2DVector(0.0f, 0.0f), C2DVector(0.0f, 0.0f));
        info.Engine.SetPersistentPrimitive(PrimitiveHandles[3], health_stamina_right_sprite, 0xc0);

        C2DVector stamina_bar_pos = gui_def.HealthBarPos + gui_def.HealthBarStaminaInnerOffset;
        float stamina_bar_width = (gui_def.HealthBarStaminaInnerOffset.X
            - gui_def.HealthBarMiddleOffset.X + health_stamina_middle_length);
        float stamina_bar_height = (float)graphic_bank.GetGraphicFrameHeight(gui_def.HealthBarStaminaInnerGraphic, 0);
        C2DBoxF scaled_stamina_bar_box(stamina_bar_pos, C2DExtentsF(stamina_as_percentage * stamina_bar_width, stamina_bar_height));
        CEnginePrimitive2DSprite stamina_bar_sprite(
            0, GFToScreen(scaled_stamina_bar_box), ENGINE_2D_LAYER_6,
            gui_def.HealthBarStaminaInnerGraphic, 0, ENGINE_PRIMITIVE_BLEND_ALPHA, ENGINE_INTERPOLATION_SET_0,
            0.0f, 0.0f, ScaleAlpha(255), 255, 255, 255, 2, C2DVector(0.0f, 0.0f), C2DVector(0.0f, 0.0f));
        info.Engine.SetPersistentPrimitive(PrimitiveHandles[4], stamina_bar_sprite, 0xc0);

        if (!World.IsPaused()) {
            if (PreviousMaxStamina != ptc_hero_stats->GetMaxStamina()) {
                ClearEffects(IncreaseEffects);
                IncreaseEffects.clear();
            }
            if (PreviousStamina < ptc_hero_stats->GetStamina())
                StaminaIncreaseFade.Open(1.0f, 1.0f, CRGBColour(0, 0, 0));
            else
                StaminaIncreaseFade.Close();
            StaminaIncreaseFade.Update(info.Interpolate.Current.GTPredictedTimeSinceLastRenderFrame);
            PreviousStamina = ptc_hero_stats->GetStamina();
            PreviousMaxStamina = ptc_hero_stats->GetMaxStamina();

            if (StaminaIncreaseFade.IsOpening() || StaminaIncreaseFade.IsOpen()) {
                if (Effects[0] != 0) {
                    Effects[0].Get()->Kill();
                    Effects[0] = static_cast<NParticleEngine::CParticleEmitter*>(0);
                }
                if (Effects[1] == 0) {
                    Effects[1] = NParticleEngine::GetParticleEmitterManager().Create2DEmitter(
                        gui_def.HealthBarStaminaIncreaseEffect, stamina_effect_pos, ENGINE_2D_LAYER_3, true,
                        CRightHandedSet(C3DVector(0.0f, 0.0f, 1.0f), C3DVector(0.0f, 1.0f, 0.0f)));
                }
            } else if (StaminaIncreaseFade.IsClosed()) {
                if (Effects[1] != 0) {
                    Effects[1].Get()->Kill();
                    Effects[1] = static_cast<NParticleEngine::CParticleEmitter*>(0);
                }
            }
        }
        if (Effects[0] == 0 && Effects[1] == 0) {
            Effects[0] = NParticleEngine::GetParticleEmitterManager().Create2DEmitter(
                gui_def.HealthBarStaminaDefaultEffect, stamina_effect_pos, ENGINE_2D_LAYER_3, true,
                CRightHandedSet(C3DVector(0.0f, 0.0f, 1.0f), C3DVector(0.0f, 1.0f, 0.0f)));
        }
    }
}

// ---------------------------------------------------------------------------------------------------------------------------------
// Behaviour test (R-WFM4-1). Everything above this line is the row text from its first #define, verbatim (work/test/mk_test.py). The
// row's Draw is driven on the real engine classes. The externals it calls are instrumented stubs, defined below as the real members.
// The engine records the row only reads (the hero, its TC map, the hero-stats component, the GUI definition, the world) are raw storage
// at the offsets the engine headers give, written through the headers' public members where they have them.
// ---------------------------------------------------------------------------------------------------------------------------------
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#include "engine/CRGBFloatColour.h"   // complete types for two by-value slots of the engine interface (link stubs below)

namespace {
enum Event {
    EV_MAIN_PLAYER = 1, EV_HERO, EV_GUI_DEF, EV_BIT_TEST, EV_STARTING_MAX, EV_SCALE_ALPHA, EV_SPRITE_BOX, EV_SUBMIT, EV_CLEAR_EFFECTS,
    EV_ERASE, EV_OPEN, EV_UPDATE, EV_IS_OPEN, EV_KILL, EV_MANAGER, EV_CREATE, EV_RHS
};
int events[256];
int event_count;
long failures;
long cases;
void Record(int e) { if (event_count >= 256) abort(); events[event_count++] = e; }
void Check(bool ok, int line)
{
    if (!ok) {
        if (failures < 12) printf("case %ld line %d failed\n", cases, line);
        ++failures;
    }
}
#define CHECK(x) Check((x), __LINE__)
int CountOf(int e) { int n = 0; for (int i = 0; i < event_count; ++i) if (events[i] == e) ++n; return n; }
int IndexOf(int e, int from) { for (int i = from; i < event_count; ++i) if (events[i] == e) return i; return -1; }

// Engine records read through header offsets (raw storage; the row reads them in place).
unsigned long hero_mem[0x40];         // CThingPlayerCreature: UsingComponents bitset +0x20, TC map vector +0x44, flags byte +0x91
unsigned long stats_mem[0x80];        // CTCHeroStats: Stamina +0x58, MaxStamina +0x5c
unsigned long def_mem[0x200];         // CPlayerGuiDef (the HealthBar* members are public: written by name)
unsigned long world_mem[0x400];       // CWorld: Paused +0xa4 (public member, written by name)
unsigned long player_mem[0x40];       // CPlayer (opaque: only passed to the stubs)
unsigned long manager_mem[0x40];      // CPlayerManager (opaque)
unsigned long emitter_mem[8][0x10];   // CParticleEmitter objects (opaque: only Kill() is called on them)
std::pair<ETCInterfaceType, CTCBase*> tc_map[1];

bool hero_present, has_stats_bit, starting_max_seen;
long starting_max;
bool fade_open_answer;
int next_emitter;
long scale_in[8], scale_count;
long last_create_effect;
C2DVector last_create_pos;
EEngine2DLayer last_create_layer;
bool last_create_start;
float rhs_up[3], rhs_forward[3];
float update_dt;
float open_args[2];
unsigned char open_colour[4];
const void* cleared_vector;
long erase_calls;
long killed[8], kill_count;

void SetStats(long stamina, long maximum)   // CTCHeroStats::Stamina +0x58 / MaxStamina +0x5c (private members; header offsets)
{
    memcpy(reinterpret_cast<char*>(stats_mem) + 0x58, &stamina, 4);
    memcpy(reinterpret_cast<char*>(stats_mem) + 0x5c, &maximum, 4);
}
CThingPlayerCreature* Hero() { return reinterpret_cast<CThingPlayerCreature*>(hero_mem); }
CTCHeroStats* Stats() { return reinterpret_cast<CTCHeroStats*>(stats_mem); }
CPlayerGuiDef* Def() { return reinterpret_cast<CPlayerGuiDef*>(def_mem); }
CWorld* WorldRec() { return reinterpret_cast<CWorld*>(world_mem); }
NParticleEngine::CParticleEmitter* Emitter(int i) { return reinterpret_cast<NParticleEngine::CParticleEmitter*>(emitter_mem[i]); }

struct Submitted {
    unsigned long handle_index;
    unsigned long flags;
    long layer;
    unsigned long bank;
    unsigned long sprite_flags;
    float tlx, tly, brx, bry;
    bool is_pos;
    unsigned char alpha;
};
Submitted submitted[8];
int submit_count;
}

// ---- the receivers: the engine interface and the graphic bank, derived from the shared headers --------------------------------------
namespace {
CEnginePrimitiveHandle* handles_base;
struct TestEngine : CIEngine {
    // The interface's other pure slots (the row calls only slot 23); each traps. Slot 8 is spelled as the header declares it.
    virtual void SetCamera(const CCamera*) { abort(); }
    virtual void SetWindow(const C2DBoxF*) { abort(); }
    virtual void Virtual08_00b27d90() { abort(); }
    virtual bool ConvertScreenPosToWorldPos(const C2DVector&, C3DVector&) const { abort(); return false; }
    virtual bool ConvertScreenPosToWorldPosAtViewDistance(float, const C2DVector&, C3DVector&) const { abort(); return false; }
    virtual bool ConvertWorldPosToScreenPos(const C3DVector&, C2DVector&) const { abort(); return false; }
    virtual bool PreChangeResolution() { abort(); return false; }
    virtual bool PostChangeResolution(unsigned long, unsigned long, unsigned long) { abort(); return false; }
    virtual void SetPersistentPrimitive(CEnginePrimitiveHandle& handle, const CEnginePrimitive& primitive, unsigned long flags)
    {
        Record(EV_SUBMIT);
        if (submit_count >= 8) abort();
        const CEnginePrimitive2DSprite& sprite = static_cast<const CEnginePrimitive2DSprite&>(primitive);
        Submitted& s = submitted[submit_count++];
        s.handle_index = (unsigned long)(&handle - handles_base);
        s.flags = flags;
        s.layer = sprite.Layer;
        s.bank = sprite.BankIndex;
        s.sprite_flags = sprite.Flags;
        s.tlx = sprite.ClipBox.TLX; s.tly = sprite.ClipBox.TLY; s.brx = sprite.ClipBox.BRX; s.bry = sprite.ClipBox.BRY;
        s.is_pos = sprite.ClipBoxIsPos;
        s.alpha = sprite.Colour.A;
    }
};
struct TestBank : CGraphicDataBank {
    virtual unsigned long GetGraphicFrameWidth(unsigned long graphic, unsigned long frame) const
    {
        Check(frame == 0, __LINE__);
        return graphic == 33 ? 10 : 999;            // HealthBarRightGraphic
    }
    virtual unsigned long GetGraphicFrameHeight(unsigned long graphic, unsigned long frame) const
    {
        Check(frame == 0, __LINE__);
        return graphic == 32 ? 8 : (graphic == 44 ? 6 : 999);   // HealthBarMiddleGraphic, HealthBarStaminaInnerGraphic
    }
};
}

// ---- instrumented stubs of the row's externals (the real members, defined for the test) -----------------------------------------
namespace { TestEngine* engine; TestBank* bank; }
CPlayer& CPlayerManager::GetMainPlayer()
{
    Record(EV_MAIN_PLAYER);
    CHECK(this == reinterpret_cast<CPlayerManager*>(manager_mem));
    return *reinterpret_cast<CPlayer*>(player_mem);
}
CThingPlayerCreature* CPlayer::GetPControlledCreature() const
{
    Record(EV_HERO);
    CHECK(this == reinterpret_cast<const CPlayer*>(player_mem));
    return hero_present ? Hero() : 0;
}
template<> bool std::bitset<274>::test(size_t n) const
{
    Record(EV_BIT_TEST);
    CHECK(reinterpret_cast<const char*>(this) == reinterpret_cast<const char*>(hero_mem) + 0x20);   // CThing::UsingComponents
    CHECK(n == 4);                                                                                  // the hero-stats interface
    return has_stats_bit;
}
const CPlayerGuiDef& __fastcall CPlayerGui::PeekGuiDef()
{
    Record(EV_GUI_DEF);
    return *Def();
}
long CTCHeroStats::GetStartingMaxStamina() const
{
    Record(EV_STARTING_MAX);
    CHECK(this == Stats());
    return starting_max;
}
unsigned char NPlayerGui::CDrawBase::ScaleAlpha(unsigned char alpha) const
{
    Record(EV_SCALE_ALPHA);
    if (scale_count < 8) scale_in[scale_count++] = alpha;
    return (unsigned char)(alpha - 55);
}
void FABLE_FASTCALL NPlayerGui::CDrawBase::ClearEffects(std::vector<CIntelligentPointer<NParticleEngine::CParticleEmitter> >& effects)
{
    Record(EV_CLEAR_EFFECTS);
    cleared_vector = &effects;
}
void CFadeInFadeOutBase::Open(float fade_in_time, float fade_out_time, CRGBColour to_colour)
{
    Record(EV_OPEN);
    open_args[0] = fade_in_time; open_args[1] = fade_out_time;
    open_colour[0] = to_colour.R; open_colour[1] = to_colour.G; open_colour[2] = to_colour.B; open_colour[3] = to_colour.A;
    Active = true; Opening = true; Closing = false;
}
void CFadeInFadeOutBase::Update(float time_delta)
{
    Record(EV_UPDATE);
    update_dt = time_delta;
}
bool CFadeInFadeOutBase::IsOpen() const
{
    Record(EV_IS_OPEN);
    return fade_open_answer;
}
void NParticleEngine::CParticleEmitter::Kill()
{
    Record(EV_KILL);
    for (int i = 0; i < 8; ++i)
        if (this == Emitter(i) && kill_count < 8) killed[kill_count++] = i;
}
namespace { unsigned long particle_manager_mem[4]; }
NParticleEngine::CParticleEmitterManager& FABLE_FASTCALL NParticleEngine::GetParticleEmitterManager()
{
    Record(EV_MANAGER);
    return *reinterpret_cast<NParticleEngine::CParticleEmitterManager*>(particle_manager_mem);
}
NParticleEngine::CParticleEmitter* NParticleEngine::CParticleEmitterManager::Create2DEmitter(long handle, const C2DVector& position,
    EEngine2DLayer layer, bool start, const CRightHandedSet& orientation)
{
    Record(EV_CREATE);
    CHECK(this == reinterpret_cast<NParticleEngine::CParticleEmitterManager*>(particle_manager_mem));
    last_create_effect = handle; last_create_pos = position; last_create_layer = layer; last_create_start = start;
    const C3DVector& forward = orientation.GetForward();
    CHECK(forward.X == rhs_forward[0] && forward.Y == rhs_forward[1] && forward.Z == rhs_forward[2]);
    return Emitter(next_emitter++);
}
CRightHandedSet::CRightHandedSet(const C3DVector& up, const C3DVector& forward) : Up(up), Forward(forward)
{
    Record(EV_RHS);
    rhs_up[0] = up.X; rhs_up[1] = up.Y; rhs_up[2] = up.Z;
    rhs_forward[0] = forward.X; rhs_forward[1] = forward.Y; rhs_forward[2] = forward.Z;
}
// CBaseIntelligentPointer 0x00A01B10 / 0x00A01C10 / 0x00A01B50 / 0x00A01B90 and the two CIntelligentPointer<CParticleEmitter> members the
// row calls out of line: a pointer holder (PData holds the item itself here; no record sharing).
namespace { long pointer_dtors; }
CBaseIntelligentPointer::CBaseIntelligentPointer() : PData(0) { }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { ++pointer_dtors; }
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return reinterpret_cast<CBaseObject*>(PData); }
void CBaseIntelligentPointer::SetPItem(CBaseObject* item) { PData = reinterpret_cast<CBaseObjectPointer*>(item); }
template<> CIntelligentPointer<NParticleEngine::CParticleEmitter>::CIntelligentPointer(NParticleEngine::CParticleEmitter* pointer)
{
    SetPItem(reinterpret_cast<CBaseObject*>(pointer));
}
template<> CIntelligentPointer<NParticleEngine::CParticleEmitter>& CIntelligentPointer<NParticleEngine::CParticleEmitter>::operator=(
    const CIntelligentPointer<NParticleEngine::CParticleEmitter>& other)
{
    SetPItem(other.GetPItem());
    return *this;
}
template<> std::vector<CIntelligentPointer<NParticleEngine::CParticleEmitter> >::iterator
std::vector<CIntelligentPointer<NParticleEngine::CParticleEmitter> >::erase(iterator first, iterator last)
{
    Record(EV_ERASE);
    ++erase_calls;
    iterator out = first;
    for (iterator in = last; in != end(); ++in, ++out) *out = *in;
    this->_M_finish = out;
    return first;
}

// ---- the two constructors that build a CDrawStamina for the test (retail 0x0064CC65 / 0x0064E24F, not called by the row) ----------
namespace {
unsigned long gui_mem[0x10], component_mem[0x10];
std::vector<CIntelligentPointer<NParticleEngine::CParticleEmitter> >* effects;
std::vector<CIntelligentPointer<NParticleEngine::CParticleEmitter> >* increase_effects;
long* previous_stamina;
long* previous_max_stamina;
CFadeInFadeOutBase* fade;
bool* drawing;
}
// The vectors get fixed test storage (STLport vector: start, finish, end of storage), so no vector growth code is instantiated.
namespace {
unsigned long handle_store[5 * 2];                                          // five CEnginePrimitiveHandle slots (8 bytes each)
unsigned long effect_store[2 * 2], increase_store[3 * 2];                   // CIntelligentPointer<CParticleEmitter> (8 bytes each)
void SetStorage(void* vec, void* first, unsigned bytes)
{
    char* range[3] = { static_cast<char*>(first), static_cast<char*>(first) + bytes, static_cast<char*>(first) + bytes };
    memcpy(vec, range, sizeof(range));
}
}
NPlayerGui::CDrawBase::CDrawBase(CPlayerGui& playerGui, std::vector<CDrawBase*>&)
    : PlayerGui(playerGui), PlayerManager(*reinterpret_cast<CPlayerManager*>(manager_mem)), World(*WorldRec()),
      Component(*reinterpret_cast<const CMainGameComponent*>(component_mem)), Bank(*bank), Drawing(false)
{
    memset(handle_store, 0, sizeof(handle_store));
    SetStorage(&PrimitiveHandles, handle_store, sizeof(handle_store));
    handles_base = &PrimitiveHandles[0];
    drawing = &Drawing;
}
NPlayerGui::CDrawStamina::CDrawStamina(CPlayerGui& playerGui, std::vector<CDrawBase*>& illustrators)
    : CDrawBase(playerGui, illustrators), PreviousStamina(-1), PreviousMaxStamina(-1)
{
    SetStorage(&Effects, effect_store, sizeof(effect_store));
    SetStorage(&IncreaseEffects, increase_store, sizeof(increase_store));
    for (int i = 0; i < 2; ++i) new (&effect_store[2 * i]) CIntelligentPointer<NParticleEngine::CParticleEmitter>;
    for (int i = 0; i < 3; ++i) new (&increase_store[2 * i]) CIntelligentPointer<NParticleEngine::CParticleEmitter>;
    memset(&StaminaIncreaseFade, 0, sizeof(StaminaIncreaseFade));
    effects = &Effects; increase_effects = &IncreaseEffects;
    previous_stamina = &PreviousStamina; previous_max_stamina = &PreviousMaxStamina; fade = &StaminaIncreaseFade;
}
void NPlayerGui::CDrawBase::ClearPrimitivesIfNecessary() { abort(); }
void NPlayerGui::CDrawBase::ClearPrimitives() { abort(); }

// ---- link stubs: the bases' out-of-line members the two receivers' vtables and constructors name (each traps if called) -----------
CBaseClass::CBaseClass() { }
CBaseClass::~CBaseClass() { }
CInitBaseClass::CInitBaseClass() { }
CInitBaseClass::~CInitBaseClass() { }
CIEngine::~CIEngine() { }
void CIEngine::Validate() const { abort(); }
bool CIEngine::Initialise(const CEngineInit&) { abort(); }
void CIEngine::Release() { abort(); }
void CIEngine::SetEnvironmentalEffectsAlwaysUpdate(bool) { abort(); }
void CIEngine::SetWorld(const CIDrawWorld*) { abort(); }
void CIEngine::WorldFrameUpdate(bool) { abort(); }
void CIEngine::PausedWorldFrameUpdate() { abort(); }
bool CIEngine::SetVideoOptions(const CEngineVideoOptions&) { abort(); }
void CIEngine::Refresh() { abort(); }
bool CIEngine::CheckPrimitiveVisibility(unsigned __int64) { abort(); }
float CIEngine::GetPrimitiveDrawDistanceFactor() const { abort(); }
void CIEngine::AddPrimitive(const CEnginePrimitive&) { abort(); }
bool CIEngine::ClipSphere(const C3DBoundingSphere&) const { abort(); }
bool CIEngine::ClipBox(const C3DBoundingBox&) const { abort(); }
void CIEngine::SetPrimitiveAnimation(CEnginePrimitiveHandle&, const CEnginePrimitiveAnimation&) { abort(); }
void CIEngine::SetPrimitivePosition(CEnginePrimitiveHandle&, const CEnginePrimitivePosition&) { abort(); }
unsigned long CIEngine::AddChildPrimitive(CEnginePrimitiveHandle&, const CEnginePrimitive&, unsigned long) { abort(); }
void CIEngine::SetChildPrimitive(CEnginePrimitiveHandle&, unsigned long, const CEnginePrimitive&, unsigned long) { abort(); }
void CIEngine::SetChildPrimitive(CEnginePrimitiveHandle&, unsigned long, CEnginePrimitiveHandle&, const CEnginePrimitive&, unsigned long) { abort(); }
void CIEngine::GetChildPrimitiveHandle(CEnginePrimitiveHandle&, unsigned long, CEnginePrimitiveHandle&) { abort(); }
void CIEngine::ClearChildPrimitive(CEnginePrimitiveHandle&, unsigned long) { abort(); }
void CIEngine::ClearAllChildPrimitives(CEnginePrimitiveHandle&) { abort(); }
void CIEngine::SetAttachedPrimitive(CEnginePrimitiveHandle&, const CEnginePrimitive&, const CEnginePrimitiveAttachmentInfo&, const CEnginePrimitiveHandle&, long, unsigned long) { abort(); }
void CIEngine::CollectPrimitiveStatsForArea(std::map<unsigned long, unsigned long, std::less<unsigned long>, std::allocator<std::pair<const unsigned long, unsigned long> > >&, const C2DBoxF&, EEnginePrimitiveStatIndex, unsigned long) const { abort(); }
void CIEngine::ProcessPrimitiveStats(const std::map<unsigned long, unsigned long, std::less<unsigned long>, std::allocator<std::pair<const unsigned long, unsigned long> > >&, EEnginePrimitiveStatIndex, unsigned long&, CArray<CCharString>&) const { abort(); }
const C3DAnimationInfo* CIEngine::GetEditorAnimation(const CWideString&) const { abort(); }
unsigned long CIEngine::AddCustomMorphTexture(CTexture&, const CCharString&) const { abort(); }
long CIEngine::GetStaticMapUpdatePassCount() { abort(); }
void CIEngine::StartStaticMapUpdatePass(const CWideString&, long, const CStaticMapGenerationVisibiilityInfo&, const CArray<CCharString>&) { abort(); }
bool CIEngine::IsStaticMapNeedingUpdate(long, const CCharString&, unsigned long) const { abort(); }
void CIEngine::UpdateStaticMap(long, const CCharString&, unsigned long, long) { abort(); }
void CIEngine::CloseStaticMapFile() { abort(); }
void CIEngine::AddMap(long, long) { abort(); }
void CIEngine::RemoveMap(long) { abort(); }
void CIEngine::SetMapAsLoaded(long) { abort(); }
void CIEngine::SetMapAsUnloaded(long) { abort(); }
void CIEngine::SetMapVisibilityAllMaps(bool) { abort(); }
void CIEngine::SetMapVisibility(long, bool) { abort(); }
void CIEngine::AreaChanged(const C2DBoxI&) { abort(); }
void CIEngine::OnActivate() { abort(); }
void CIEngine::OnDeactivate() { abort(); }
bool CIEngine::IsActive() const { abort(); }
void CIEngine::SetStaticMapFileForUse(const CWideString&) { abort(); }
void CIEngine::SetLandscapeDebugTintColour(long, CRGBColour) { abort(); }
void CIEngine::ReloadLocalDetailDefs() { abort(); }
void CIEngine::StartNewScene(unsigned long, float) { abort(); }
void CIEngine::CutscenePreload(bool, bool) { abort(); }
void CIEngine::CutsceneAddCameraAngle(const CCamera&) { abort(); }
void CIEngine::ChangeCameraAngle() { abort(); }
bool CIEngine::IsPreloaded() const { abort(); }
void CIEngine::UpdateTextureMorphCache(const CArray<CEngineTextureMorph>&, bool, float, const std::set<long, std::less<long>, std::allocator<long> >*) { abort(); }
void CIEngine::SetScreenColourFilter(const CEngineColourFilterSettings&) { abort(); }
void CIEngine::SetSpotlightShadowMode(bool) { abort(); }
void CIEngine::SetSeaBodyToRender(CCharString) { abort(); }
void CIEngine::UpdateDebugOverlay(long, const CRGBColour*, const C2DBoxI&) { abort(); }
void CIEngine::EnableDebugOverlay(long, bool, bool) { abort(); }
void CIEngine::SetGlobalLightingParameters(const C3DVector&, const CRGBFloatColour&, const CRGBFloatColour&, const CRGBFloatColour&) { abort(); }
void CIEngine::Set2DPrimitiveLightingParameters(const C3DVector&, const CRGBFloatColour&, const CRGBFloatColour&, const CRGBFloatColour&) { abort(); }
void CIEngine::SetRenderTargetTexture(const CTexture*) { abort(); }
CTexture* CIEngine::AllocateTextureFromEngineResourcePools(unsigned long, const C2DExtentsI&, long, const CPixelFormat&) { abort(); }
void CIEngine::FreeTextureFromEngineResourcePools(CTexture*) { abort(); }
CMovableResourceMemoryPool* CIEngine::GetLoadingMemoryPool() { abort(); }
CMovableResourceMemoryPool* CIEngine::GetAnimationMemoryPool() { abort(); }
CGPUScratchBufferTextureManager* CIEngine::GetScratchBufferTextureManager() { abort(); }
bool CIEngine::DeallocateShadowBuffer() { abort(); }
void CIEngine::ReallocateShadowBuffer() { abort(); }
void CIEngine::Enable3DSceneRendering(bool) { abort(); }
bool CIEngine::Is3DSceneRenderingEnabled() { abort(); }
void CIEngine::Enable2DSceneRendering(bool) { abort(); }
bool CIEngine::Is2DSceneRenderingEnabled() { abort(); }
void CIEngine::OverrideRain(float) { abort(); }
void CIEngine::OverrideSnow(float) { abort(); }
void CIEngine::RenderColorFilteredQuad(float, float, const C4DVector&, float, float, CTexture*) { abort(); }
const CRGBFloatColour CIEngine::PeekGlobalDiffuseColour() const { abort(); }
const CRGBFloatColour CIEngine::PeekGlobalAmbientColour() const { abort(); }

void CGraphicDataBank::_vslot00() { abort(); }
void CGraphicDataBank::_vslot01() { abort(); }
void CGraphicDataBank::_vslot02() { abort(); }
void CGraphicDataBank::_vslot03() { abort(); }
void CGraphicDataBank::_vslot04() { abort(); }
void CGraphicDataBank::_vslot05() { abort(); }
void CGraphicDataBank::_vslot06() { abort(); }
void CGraphicDataBank::_vslot07() { abort(); }
void CGraphicDataBank::_vslot08() { abort(); }
void CGraphicDataBank::_vslot09() { abort(); }
void CGraphicDataBank::_vslot10() { abort(); }
void CGraphicDataBank::_vslot11() { abort(); }
void CGraphicDataBank::_vslot12() { abort(); }
void CGraphicDataBank::_vslot13() { abort(); }
void CGraphicDataBank::_vslot14() { abort(); }
void CGraphicDataBank::_vslot15() { abort(); }
void CGraphicDataBank::_vslot16() { abort(); }
void CGraphicDataBank::_vslot17() { abort(); }
void CGraphicDataBank::_vslot18() { abort(); }
void CGraphicDataBank::_vslot19() { abort(); }
void CGraphicDataBank::_vslot20() { abort(); }
unsigned long CGraphicDataBank::GetGraphicFrameWidth(unsigned long, unsigned long) const { abort(); }
unsigned long CGraphicDataBank::GetGraphicFrameHeight(unsigned long, unsigned long) const { abort(); }
unsigned long CGraphicDataBank::GetGraphicMaxWidth(unsigned long) const { abort(); }
unsigned long CGraphicDataBank::GetGraphicMaxHeight(unsigned long) const { abort(); }

// ---- the two out-of-line constructors the row's sprites use (C2DBoxF corners 0x004371A0; the box sprite constructor) -------------
C2DBoxF::C2DBoxF(const C2DVector& top_left, const C2DVector& bottom_right) : TLX(top_left.X), TLY(top_left.Y), BRX(bottom_right.X), BRY(bottom_right.Y) { }
CEnginePrimitive2DSprite::CEnginePrimitive2DSprite(unsigned __int64 id, const C2DBoxF& box, EEngine2DLayer layer, unsigned long bank_index,
    unsigned long frame, EEnginePrimitiveBlendMode blend, EEngineInterpolationSet interpolation, float start_angle, float end_angle,
    unsigned char alpha, unsigned char r, unsigned char g, unsigned char b, unsigned long flags, const C2DVector& uv_start,
    const C2DVector& uv_end)
    : CEnginePrimitive((EEnginePrimitiveType)34, id, interpolation), ClipBox(box), Layer(layer), BankIndex(bank_index), Frame(frame),
      StartAngle(start_angle), EndAngle(end_angle), BlendMode(blend), Colour(r, g, b, alpha), ClipBoxIsPos(false), Flags(flags), Texture(0),
      UVOffsetsStart(uv_start), UVOffsetsEnd(uv_end)
{
    Record(EV_SPRITE_BOX);
}

// ---- scenarios -------------------------------------------------------------------------------------------------------------------
namespace {
unsigned long info_mem[0x74 / 4];          // CEnginePrimitivePrepareInfo: Interpolate.Current +0x00, Engine reference +0x34 (header)
const CEnginePrimitivePrepareInfo& Info(float dt)
{
    memset(info_mem, 0, sizeof(info_mem));
    reinterpret_cast<CInterpolationInfo*>(info_mem)->Current.GTPredictedTimeSinceLastRenderFrame = dt;
    CIEngine* e = engine;
    memcpy(reinterpret_cast<char*>(info_mem) + 0x34, &e, sizeof(e));
    return *reinterpret_cast<const CEnginePrimitivePrepareInfo*>(info_mem);
}
NParticleEngine::CParticleEmitter* Item(int i) { return (*effects)[i].Get(); }
void SetItem(int i, int emitter) { (*effects)[i] = CIntelligentPointer<NParticleEngine::CParticleEmitter>(emitter < 0 ? 0 : Emitter(emitter)); }

NPlayerGui::CDrawStamina* Fresh(long stamina, long maximum, long starting)
{
    static std::vector<NPlayerGui::CDrawBase*> list;
    ++cases;
    event_count = 0; submit_count = 0; scale_count = 0; kill_count = 0; erase_calls = 0; cleared_vector = 0; next_emitter = 0;
    hero_present = true; has_stats_bit = true; fade_open_answer = false;
    memset(hero_mem, 0, sizeof(hero_mem)); memset(stats_mem, 0, sizeof(stats_mem));
    tc_map[0].first = (ETCInterfaceType)4; tc_map[0].second = reinterpret_cast<CTCBase*>(Stats());
    std::pair<ETCInterfaceType, CTCBase*>* range[2] = { tc_map, tc_map + 1 };
    memcpy(reinterpret_cast<char*>(hero_mem) + 0x44, range, sizeof(range));                 // CThing TC map: begin, end
    SetStats(stamina, maximum); starting_max = starting;
    WorldRec()->Paused = false;
    return new NPlayerGui::CDrawStamina(*reinterpret_cast<CPlayerGui*>(gui_mem), list);
}
void Again() { event_count = 0; submit_count = 0; scale_count = 0; kill_count = 0; erase_calls = 0; cleared_vector = 0; ++cases; }
bool Near(float a, float b) { return a - b < 0.001f && b - a < 0.001f; }
void CheckSprites(float middle, float fill)
{
    CHECK(submit_count == 4);
    static const unsigned long handle[4] = { 0, 2, 3, 4 };
    static const long layer[4] = { ENGINE_2D_LAYER_4, ENGINE_2D_LAYER_7, ENGINE_2D_LAYER_7, ENGINE_2D_LAYER_6 };
    static const unsigned long graphic[4] = { 31, 32, 33, 44 };
    static const unsigned long sprite_flags[4] = { 0, 2, 2, 2 };
    for (int i = 0; i < 4 && i < submit_count; ++i) {
        CHECK(submitted[i].handle_index == handle[i]);
        CHECK(submitted[i].flags == 0xc0);
        CHECK(submitted[i].layer == layer[i]);
        CHECK(submitted[i].bank == graphic[i]);
        CHECK(submitted[i].sprite_flags == sprite_flags[i]);
        CHECK(submitted[i].alpha == 200);
    }
    CHECK(scale_count == 4);
    for (int i = 0; i < scale_count; ++i) CHECK(scale_in[i] == 255);
    // stamina graphic at HealthBarPos + HealthBarStaminaOffset, a position sprite
    CHECK(submitted[0].is_pos && Near(submitted[0].tlx, 12) && Near(submitted[0].tly, 28) && Near(submitted[0].brx, 12) && Near(submitted[0].bry, 28));
    // middle bar: HealthBarPos + StaminaBackOffset + MiddleOffset, (MiddleLength - right width) * max / starting max wide, middle height
    CHECK(!submitted[1].is_pos && Near(submitted[1].tlx, 14) && Near(submitted[1].tly, 29));
    CHECK(Near(submitted[1].brx, 14 + middle) && Near(submitted[1].bry, 37));
    // right cap at the end of the middle bar
    CHECK(submitted[2].is_pos && Near(submitted[2].tlx, 14 + middle) && Near(submitted[2].tly, 29));
    // fill: HealthBarPos + StaminaInnerOffset, stamina fraction of (Inner.X - Middle.X + middle) wide, inner height
    CHECK(!submitted[3].is_pos && Near(submitted[3].tlx, 15) && Near(submitted[3].tly, 30));
    CHECK(Near(submitted[3].brx, 15 + fill) && Near(submitted[3].bry, 36));
}
}

int main()
{
    TestEngine the_engine; engine = &the_engine;
    TestBank the_bank; bank = &the_bank;
    CPlayerGuiDef* def = Def();
    def->HealthBarPos = C2DVector(10.0f, 20.0f);
    def->HealthBarStaminaOffset = C2DVector(2.0f, 8.0f);
    def->HealthBarStaminaGraphic = 31;
    def->HealthBarStaminaEffectOffset = C2DVector(1.0f, 1.0f);
    def->HealthBarStaminaBackOffset = C2DVector(3.0f, 5.0f);
    def->HealthBarMiddleOffset = C2DVector(1.0f, 4.0f);
    def->HealthBarMiddleLength = 100.0f;
    def->HealthBarMiddleGraphic = 32;
    def->HealthBarRightGraphic = 33;
    def->HealthBarStaminaInnerOffset = C2DVector(5.0f, 10.0f);
    def->HealthBarStaminaInnerGraphic = 44;
    def->HealthBarStaminaDefaultEffect = 71;
    def->HealthBarStaminaIncreaseEffect = 72;

    // 1. no controlled creature: nothing but the two lookups
    NPlayerGui::CDrawStamina* d = Fresh(30, 60, 60);
    hero_present = false;
    d->Draw(Info(0.5f));
    CHECK(event_count == 2 && events[0] == EV_MAIN_PLAYER && events[1] == EV_HERO);
    CHECK(!*drawing && *previous_stamina == -1);

    // 2. a dead hero (CThing flags +0x91 bit 0): the same
    d = Fresh(30, 60, 60);
    reinterpret_cast<unsigned char*>(hero_mem)[0x91] = 1;
    d->Draw(Info(0.5f));
    CHECK(event_count == 2 && !*drawing && submit_count == 0);

    // 3. first frame: previous stamina adopted, four sprites, the fade closed and updated, the default effect created
    d = Fresh(30, 60, 60);
    d->Draw(Info(0.25f));
    CHECK(*drawing);
    CHECK(events[0] == EV_MAIN_PLAYER && events[1] == EV_HERO && events[2] == EV_GUI_DEF && events[3] == EV_BIT_TEST);
    CheckSprites(90.0f, 47.0f);
    CHECK(CountOf(EV_STARTING_MAX) == 1);
    CHECK(CountOf(EV_CLEAR_EFFECTS) == 0 && CountOf(EV_OPEN) == 0 && erase_calls == 0);
    CHECK(fade->Closing && !fade->Opening);
    CHECK(CountOf(EV_UPDATE) == 1 && Near(update_dt, 0.25f) && IndexOf(EV_UPDATE, 0) > IndexOf(EV_SUBMIT, 0));
    CHECK(CountOf(EV_IS_OPEN) == 1 && IndexOf(EV_IS_OPEN, 0) > IndexOf(EV_UPDATE, 0));
    CHECK(*previous_stamina == 30 && *previous_max_stamina == 60);
    CHECK(CountOf(EV_CREATE) == 1 && events[event_count - 1] == EV_CREATE && last_create_effect == 71);
    CHECK(Near(last_create_pos.X, 13) && Near(last_create_pos.Y, 29) && last_create_layer == ENGINE_2D_LAYER_3 && last_create_start);
    CHECK(rhs_up[0] == 0 && rhs_up[1] == 0 && rhs_up[2] == 1 && rhs_forward[0] == 0 && rhs_forward[1] == 1 && rhs_forward[2] == 0);
    CHECK(Item(0) == Emitter(0) && Item(1) == 0 && kill_count == 0);

    // 4. same frame again: nothing new is created (the default effect is alive)
    Again();
    d->Draw(Info(0.25f));
    CheckSprites(90.0f, 47.0f);
    CHECK(CountOf(EV_CREATE) == 0 && Item(0) == Emitter(0));

    // 5. stamina rises and the maximum changes: increase effects cleared, the fade opened, default killed, increase effect created
    SetStats(40, 120);
    Again();
    d->Draw(Info(0.5f));
    CheckSprites(180.0f, 184.0f * 40.0f / 120.0f);
    CHECK(CountOf(EV_CLEAR_EFFECTS) == 1 && cleared_vector == increase_effects && erase_calls == 1 && increase_effects->empty());
    CHECK(IndexOf(EV_ERASE, 0) > IndexOf(EV_CLEAR_EFFECTS, 0));
    CHECK(CountOf(EV_OPEN) == 1 && open_args[0] == 1.0f && open_args[1] == 1.0f);
    CHECK(open_colour[0] == 0 && open_colour[1] == 0 && open_colour[2] == 0);
    CHECK(IndexOf(EV_UPDATE, 0) > IndexOf(EV_OPEN, 0) && CountOf(EV_IS_OPEN) == 0);   // IsOpening() short-circuits IsOpen()
    CHECK(kill_count == 1 && killed[0] == 0 && Item(0) == 0);
    CHECK(CountOf(EV_CREATE) == 1 && last_create_effect == 72 && Item(1) == Emitter(1));
    CHECK(*previous_stamina == 40 && *previous_max_stamina == 120);

    // 6. still opening, the increase effect alive: nothing killed or created
    Again();
    SetStats(45, 120);
    d->Draw(Info(0.5f));
    CHECK(CountOf(EV_OPEN) == 1 && CountOf(EV_CLEAR_EFFECTS) == 0 && kill_count == 0 && CountOf(EV_CREATE) == 0);
    CHECK(Item(1) == Emitter(1) && Item(0) == 0);

    // 7. stamina stops rising while the fade is still active (closing): the increase effect stays
    Again();
    d->Draw(Info(0.5f));
    CHECK(CountOf(EV_OPEN) == 0 && fade->Closing && !fade->Opening && CountOf(EV_IS_OPEN) == 1);
    CHECK(kill_count == 0 && CountOf(EV_CREATE) == 0 && Item(1) == Emitter(1));

    // 8. fully open (IsOpen) with no increase effect: the increase effect is created again, the default killed
    Again();
    next_emitter = 3;
    SetItem(1, -1); SetItem(0, 2);
    fade_open_answer = true;
    d->Draw(Info(0.5f));
    CHECK(kill_count == 1 && killed[0] == 2 && Item(0) == 0 && Item(1) == Emitter(3) && last_create_effect == 72);
    fade_open_answer = false;

    // 9. the fade has finished closing (inactive): the increase effect is killed and the default comes back
    Again();
    fade->Active = false;
    next_emitter = 5;
    d->Draw(Info(0.5f));
    CHECK(kill_count == 1 && killed[0] == 3 && Item(1) == 0);
    CHECK(CountOf(EV_CREATE) == 1 && last_create_effect == 71 && Item(0) == Emitter(5));

    // 10. paused: sprites only, no fade work, previous values kept; an empty pair still gets the default effect
    Again();
    WorldRec()->Paused = true;
    SetStats(10, 120);
    SetItem(0, -1);
    next_emitter = 6;
    d->Draw(Info(0.5f));
    CHECK(submit_count == 4 && CountOf(EV_UPDATE) == 0 && CountOf(EV_OPEN) == 0 && CountOf(EV_IS_OPEN) == 0);
    CHECK(*previous_stamina == 45 && *previous_max_stamina == 120);
    CHECK(CountOf(EV_CREATE) == 1 && last_create_effect == 71 && Item(0) == Emitter(6));
    Again();
    d->Draw(Info(0.5f));
    CHECK(CountOf(EV_CREATE) == 0 && kill_count == 0);

    // 11. a pre-set previous stamina below the current one on a first frame: no adoption, so the fade opens
    d = Fresh(50, 60, 60);
    *previous_stamina = 20; *previous_max_stamina = 60;
    d->Draw(Info(0.5f));
    CHECK(CountOf(EV_OPEN) == 1 && CountOf(EV_CLEAR_EFFECTS) == 0 && *previous_stamina == 50);
    CHECK(CountOf(EV_CREATE) == 1 && last_create_effect == 72 && Item(1) == Emitter(0) && Item(0) == 0);

    if (failures) { printf("0064ccb3_TEST FAIL (%ld)\n", failures); return 1; }
    printf("0064ccb3_TEST PASS (%ld cases)\n", cases);
    return 0;
}
