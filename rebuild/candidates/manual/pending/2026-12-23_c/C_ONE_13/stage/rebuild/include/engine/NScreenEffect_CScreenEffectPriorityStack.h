#ifndef FABLE_ENGINE_NSCREENEFFECT_CSCREENEFFECTPRIORITYSTACK_H
#define FABLE_ENGINE_NSCREENEFFECT_CSCREENEFFECTPRIORITYSTACK_H
#ifdef FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_FULL
// Retail opt-in (Codex pass18): original full stack fields, native offsets and
// actual STLport list/set representations; existing declaration branch is untouched.
#include "engine/CEnvironmentSpellEffectInterface.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
namespace NScreenEffect {
enum ScreenEffectPriority {SCREEN_EFFECT_PRIORITY_OTHER=0,SCREEN_EFFECT_PRIORITY_SCRIPT=1,SCREEN_EFFECT_PRIORITY_SPELL=2,NUM_SCREEN_EFFECT_PRIORITIES=3};
class CScreenEffectPriorityStack {
public:
 struct CStackEntry {CStackEntry(long frames):curdurationcount(0),durationcount(frames),fadingout(false){}virtual ~CStackEntry(){}long curdurationcount,durationcount;bool fadingout;};
 struct CRadialBlurEntry:public CStackEntry {
  CRadialBlurEntry(const CEnvironmentSpellEffectInterface::CRadialBlurParams& p,const CEnvironmentSpellEffectInterface::CRadialBlurPositionParams& pos,long frames):CStackEntry(frames),param(p),posparam(pos){}
  CRadialBlurEntry(const CRadialBlurEntry&);
  virtual ~CRadialBlurEntry(){}
  CEnvironmentSpellEffectInterface::CRadialBlurParams param;
  CEnvironmentSpellEffectInterface::CRadialBlurPositionParams posparam;
 };
#ifdef FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_DISPLACEMENT_ENTRY_CTOR
 // Opt-in (wfm4 SFX, row 0x00881780 InsertDisplacementEntry): FableWin.pdb ??0CDisplacementMonochromeEffectColourEntry@CScreenEffectPriorityStack@
 // NScreenEffect@@QAE@ABVCRGBFloatColour@@J@Z (colour, frames); inline in retail (0x00881780 builds the entry in its frame: the
 // CDisplacementMonochromeEffectColourEntry vptr 0x01277FF8, the CStackEntry fields, the colour at +0x10). Same members and layout.
 struct CDisplacementMonochromeEffectColourEntry:public CStackEntry {
  CDisplacementMonochromeEffectColourEntry(const CRGBFloatColour& c,long frames):CStackEntry(frames),paramcol(c){}
  CRGBFloatColour paramcol;
 };
#else
 struct CDisplacementMonochromeEffectColourEntry:public CStackEntry {CRGBFloatColour paramcol;};
#endif
 struct CScreenFilterEntry;
 struct CThingGraphicArgPasser;
 typedef std::vector<CThingGraphicArgPasser> ThingGraphicArgPassers;
#ifdef FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_CTOR
 // Opt-in (row 0x006B84B0): the constructor of both PDBs. Declaration only.
 CScreenEffectPriorityStack();                                                                     // 0x00881370
#endif
 virtual ~CScreenEffectPriorityStack();
#ifdef FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_RADIALBLURPARAMS_ONE
 // Opt-in (rows 0x006B8350, 0x00880F60, 0x00881010, 0x008810C0, 0x00881150, 0x008811D0): both PDBs, the handle is the entry. Declarations only.
 CEnvironmentSpellEffectInterface::CRadialBlurParams GetRadialBlurParam(void* key) const;          // 0x00880F60
 void SetAreaCenter(void* key, const C3DVector& center);                                           // 0x00881010
 void SetBlurCenter(void* key, const C3DVector& center);                                           // 0x008810C0
 void SetAreaTrackPos(void* key, ENVIRONMENT_RADIAL_BLUR_TRACK_POSITION track);                    // 0x00881150
 void SetBlurTrackPos(void* key, ENVIRONMENT_RADIAL_BLUR_TRACK_POSITION track);                    // 0x008811D0
#endif
 void* InsertRadialBlurEntry(float,const CEnvironmentSpellEffectInterface::CRadialBlurParams&,const CEnvironmentSpellEffectInterface::CRadialBlurPositionParams&,ScreenEffectPriority);
 void ScreenFilterSetFlags(const ThingGraphicArgPassers&,void*);
#ifdef FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_DELETE_ENTRIES
 // FableWin and Ego_r expose the same public void-pointer API for the three effect stacks.
 void DeleteRadialBlurEntry(void* key, float dur_secs);
 void DeleteDisplacementEntry(void* key, float dur_secs);
 void DeleteScreenFilterEntry(void* key, float dur_secs);
#endif
#ifdef FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_DISPLACEMENT_ENTRY_CTOR
 // Ego_r.pdb 0x008C26F0 + FableWin.pdb 0x02A58B20 ?InsertDisplacementEntry@CScreenEffectPriorityStack@NScreenEffect@@QAEPAXMABVCRGBFloatColour@@
 // W4ScreenEffectPriority@2@@Z = retail 0x00881780.
 void* InsertDisplacementEntry(float,const CRGBFloatColour&,ScreenEffectPriority);
#endif
#ifdef FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_CURRENTPARAMS
 // Retail opt-in (PLAN3 G07, row 0x006B8640 CEnvironmentSpellEffectInterpolator::FrameUpdate): Ego_r.pdb 0x008C2D60 / FableWin.pdb
 // 0x02A59D20 ?Process@CScreenEffectPriorityStack@NScreenEffect@@QAEXXZ = retail 0x00880E50 (declaration only), and the four current-record
 // accessors FableWin.pdb names (0x0246D2B0 / 0x0246D2E0 / 0x0246D310 / 0x0246D350, inline in retail: FrameUpdate copies the records
 // straight out of the stack's +0x1C / +0x4C / +0x84 / +0xAC slots).
 void Process();                                                                                   // 0x00880E50
 CEnvironmentSpellEffectInterface::CRadialBlurParams GetCurrentRadialBlurParams() const {return CurrentRadialBlurParams;}
 CEnvironmentSpellEffectInterface::CRadialBlurPositionParams GetCurrentRadialBlurPosParams() const {return CurrentRadialBlurPosParams;}
 CRGBFloatColour GetCurrentDisplacementParams() const {return CurrentDisplacementParam;}
 CEnvironmentSpellEffectInterface::CScreenFilterParams GetCurrentScreenFilterParam() const {return CurrentScreenFilterParam;}
#endif
#ifdef FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_PROCESS_TEMPLATE
 // Retail opt-in (PLAN3 G08, row 0x00880E50 Process): the per-effect custom process interface, its three processes and the private
 // Process<list> template (Ego_r / FableWin name sets). Virtual order from the retail vtables CRadialBlurProcess 0x0127803C /
 // CDisplacementProcess 0x01278014 / CScreenFilterProcess 0x01278028: slot 0 scalar deleting destructor (0x008826F0 / 0x00882720 /
 // 0x00882750), 1 ResetToDefault (0x00880EC0 / 0x008809F0 / 0x00880A10), 2 OnErase (0x008826E0 / 0x00882000 / 0x00880F50), 3 Process
 // (0x00880AE0 / 0x00880D50 / 0x00880E00). Each process is {vptr, TheStack} (Ego_r.pdb struct_layouts), built inline by
 // ??0..@QAE@PAV12@@Z; each inline destructor clears TheStack (retail's deleting destructors 0x008826F0 / 0x00882720 / 0x00882750
 // store 0 to +4 before the base vptr, 38 bytes). The template instances are 0x00883530 / 0x00883640 / 0x00883750 (private: AAE).
 class ICustomProcessInterface {
 public:
  virtual ~ICustomProcessInterface() {}
  virtual void ResetToDefault() = 0;                                  // slot 1
  virtual void OnErase(CStackEntry* entry) = 0;                       // slot 2
  virtual void Process(float weight, const CStackEntry* entry) = 0;   // slot 3
 };
 class CRadialBlurProcess : public ICustomProcessInterface {
 public:
  CRadialBlurProcess(CScreenEffectPriorityStack* stack) : TheStack(stack) {}
  virtual ~CRadialBlurProcess() { TheStack = 0; }
  virtual void ResetToDefault();                                      // 0x00880EC0
  virtual void OnErase(CStackEntry* entry);                           // 0x008826E0
  virtual void Process(float weight, const CStackEntry* entry);       // 0x00880AE0
  CScreenEffectPriorityStack* TheStack;
 };
 class CDisplacementProcess : public ICustomProcessInterface {
 public:
  CDisplacementProcess(CScreenEffectPriorityStack* stack) : TheStack(stack) {}
  virtual ~CDisplacementProcess() { TheStack = 0; }
  virtual void ResetToDefault();                                      // 0x008809F0
  virtual void OnErase(CStackEntry* entry);                           // 0x00882000
  virtual void Process(float weight, const CStackEntry* entry);       // 0x00880D50
  CScreenEffectPriorityStack* TheStack;
 };
 class CScreenFilterProcess : public ICustomProcessInterface {
 public:
  CScreenFilterProcess(CScreenEffectPriorityStack* stack) : TheStack(stack) {}
  virtual ~CScreenFilterProcess() { TheStack = 0; }
  virtual void ResetToDefault();                                      // 0x00880A10
  virtual void OnErase(CStackEntry* entry);                           // 0x00880F50
  virtual void Process(float weight, const CStackEntry* entry);       // 0x00880E00
  CScreenEffectPriorityStack* TheStack;
 };
private:
 template <class T> void Process(T* stacks, ICustomProcessInterface* process);   // 0x00883530 / 0x00883640 / 0x00883750
public:
#endif
#ifdef FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_INSERT_FILTER_PASS30
 void* InsertScreenFilterEntry(float, const CEnvironmentSpellEffectInterface::CScreenFilterParams&, const ThingGraphicArgPassers&, ScreenEffectPriority);
#endif
private:
 std::list<CRadialBlurEntry> RadialParamStack[NUM_SCREEN_EFFECT_PRIORITIES];
 std::set<CStackEntry*> RadialBlurKeys;
 CEnvironmentSpellEffectInterface::CRadialBlurParams CurrentRadialBlurParams;
 CEnvironmentSpellEffectInterface::CRadialBlurPositionParams CurrentRadialBlurPosParams;
 std::list<CDisplacementMonochromeEffectColourEntry> DisplacementParamStack[NUM_SCREEN_EFFECT_PRIORITIES];
 std::set<CStackEntry*> DisplacementKeys;
 CRGBFloatColour CurrentDisplacementParam;
 std::list<CScreenFilterEntry> ScreenFilterParamStack[NUM_SCREEN_EFFECT_PRIORITIES];
 std::set<CStackEntry*> ScreenFilterKeys;
 CEnvironmentSpellEffectInterface::CScreenFilterParams CurrentScreenFilterParam;
};
#ifdef FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_SCREENFILTERENTRY
// Row 0x00881A40 opt-in (ScreenFilterSetFlags): the screen-filter records. Ego_r.pdb struct_layouts: CThingGraphicArgPasser 9 bytes
// {CIntelligentPointer<CThing> thing +0; bool bypassSet +8} (byte-packed: `imul 38E38E39h` /9); CScreenFilterEntry 64 bytes
// {CStackEntry +0; CScreenFilterParams param +0x10; map<CThing*,CThingGraphicByPassFlagState> reset +0x30}; CThingGraphicByPassFlagState
// 9 bytes {CIntelligentPointer<CThing> thing +0; bool bypassReset +8}. The includer supplies engine/CIntelligentPointer.h
// (FABLE_RETAIL_CINTELLIGENTPOINTER) and a complete CThing / NGraphicAppearance::CTCGraphicAppearance first.
#pragma pack(push, 1)
struct CScreenEffectPriorityStack::CThingGraphicArgPasser {
 CIntelligentPointer<CThing> thing;
 bool bypassSet;
};
#pragma pack(pop)
struct CScreenEffectPriorityStack::CScreenFilterEntry : public CStackEntry {
#pragma pack(push, 1)
 // class, not struct: Ego_r.pdb / FableWin.pdb mangle it VCThingGraphicByPassFlagState@CScreenFilterEntry@... (class key V).
 class CThingGraphicByPassFlagState {
 public:
  CThingGraphicByPassFlagState():thing(0),bypassReset(false){}
  void Reset(){
   if(thing.GetPItem()!=0){
    if(!static_cast<CThing*>(thing.GetPItem())->IsDead()){
     NGraphicAppearance::CTCGraphicAppearance* graphic=static_cast<CThing*>(thing.GetPItem())->GetTCGraphicAppearance();
     if(graphic) graphic->SetByPassColorFilter(bypassReset);
    }
   }
  }
  CIntelligentPointer<CThing> thing;
  bool bypassReset;
 };
#pragma pack(pop)
#ifdef FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_INSERT_FILTER_PASS30
 CScreenFilterEntry(long duration) : CStackEntry(duration) {}
#ifdef FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_SCREENFILTER_DTOR_OWNER_PASS30
 virtual ~CScreenFilterEntry();
#else
 virtual ~CScreenFilterEntry() {}
#endif
#endif
 CEnvironmentSpellEffectInterface::CScreenFilterParams param;
 std::map<CThing*,CThingGraphicByPassFlagState> reset;
};
#endif
}
#else
// NScreenEffect::CScreenEffectPriorityStack (new, chunk 765): only the ScreenFilterSetFlags entry row 0x006B83E0 forwards to is
// modelled. Ego_r.pdb / FableWin.pdb ?ScreenFilterSetFlags@CScreenEffectPriorityStack@NScreenEffect@@QAEXABV?$vector@
// UCThingGraphicArgPasser@CScreenEffectPriorityStack@NScreenEffect@@V?$allocator@..@std@@@std@@PAX@Z = retail 0x00881A40.
// Header debt: the members (Ego_r 0x120 bytes of STLport list[3] / set stacks, whose retail sizes shrink) are not modelled, so the
// class here is member-less (sizeof 1, not the retail size): an includer may hold it only as a trailing member it never sizes.
namespace std { template <class T> class allocator; template <class T, class A> class vector; }
#ifdef FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_ARGPASSER
// Chunk 1010 (row 0x008A9880 CGameScriptInterface::ScreenFilterFadeTo): the record and the priority enum.
// CThingGraphicArgPasser: Ego_r.pdb 9 bytes {CIntelligentPointer<CThing> thing +0x0; bool bypassSet +0x8} (retail walks it with
// `add esi,9`, 0x008A99C7, and `imul 38E38E39h` in _M_insert_overflow 0x006A3950), so the struct is byte-packed; FableWin.pdb
// ??0CThingGraphicArgPasser@CScreenEffectPriorityStack@NScreenEffect@@QAE@PAVCThing@@_N@Z (inline in retail: the base ctor 0x00A01B10,
// the vptr, SetPItem 0x00A01B90, the flag store), the copy ctor ..@ABU012@ and ??1 (implicit, ~CBaseIntelligentPointer 0x00A01C10).
// The includer supplies engine/CIntelligentPointer.h (FABLE_RETAIL_CINTELLIGENTPOINTER + _COPY) and a complete CThing first.
// ScreenEffectPriority: the enum of the PDB's W4ScreenEffectPriority@NScreenEffect@@ parameters; the script interface passes 1
// (enumerator names are not in the PDB dumps on disk: SCREEN_EFFECT_PRIORITY_SCRIPT is the landed 0x008901C0 spelling).
namespace NScreenEffect {
// SCREEN_EFFECT_PRIORITY_SPELL = 2: the FULL branch's enumerator (same enum, same value), passed by CTCBulletTime::UnPause 0x0079D7E0.
enum ScreenEffectPriority { SCREEN_EFFECT_PRIORITY_SCRIPT = 1, SCREEN_EFFECT_PRIORITY_SPELL = 2, SCREEN_EFFECT_PRIORITY_FORCE_DWORD = 0x7fffffff };
class CScreenEffectPriorityStack {
public:
#pragma pack(push, 1)
    struct CThingGraphicArgPasser {
        CThingGraphicArgPasser(CThing* thing_, bool bypass_set) : thing(thing_), bypassSet(bypass_set) { }
        CIntelligentPointer<CThing> thing;                               // +0x00
        bool bypassSet;                                                  // +0x08
    };
#pragma pack(pop)
#else
namespace NScreenEffect {
class CScreenEffectPriorityStack {
public:
    struct CThingGraphicArgPasser;
#endif
    typedef std::vector<CThingGraphicArgPasser, std::allocator<CThingGraphicArgPasser> > ThingGraphicArgPassers;
    void ScreenFilterSetFlags(const ThingGraphicArgPassers& things, void* handle);   // 0x00881A40
#ifdef FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_DELETESCREENFILTERENTRY
    // Opt-in (NF122, row 0x006B83F0 CEnvironmentSpellEffectInterpolator::ScreenFilterFadeOut): Ego_r.pdb / FableWin.pdb
    // ?DeleteScreenFilterEntry@CScreenEffectPriorityStack@NScreenEffect@@QAEXPAXM@Z = retail 0x008818A0 (the third of the
    // DeleteRadialBlurEntry 0x00881820 / DeleteDisplacementEntry 0x00881860 run, Ego_r 0x008C2320 / 0x008C23A0 / 0x008C2430).
    // Declaration only.
    void DeleteScreenFilterEntry(void* handle, float fadeTime);       // 0x008818A0
#endif
#ifdef FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_DELETERADIALBLURENTRY
    // Opt-in (NF197, 2026-11-20, row 0x006B82E0 CEnvironmentSpellEffectInterpolator::RadialBlurFadeOut): Ego_r.pdb 0x008C2320 + FableWin.pdb
    // 0x02A58AB0 ?DeleteRadialBlurEntry@CScreenEffectPriorityStack@NScreenEffect@@QAEXPAXM@Z = retail 0x00881820 (the first of the
    // DeleteScreenFilterEntry run above). Declaration only.
    void DeleteRadialBlurEntry(void* handle, float fadeTime);         // 0x00881820
#endif
#ifdef FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_CLEAR_ONE
    // Opt-in (row 0x006B8410): Ego_r.pdb / FableWin.pdb ?Clear@CScreenEffectPriorityStack@NScreenEffect@@QAEXXZ. Declaration only.
    void Clear();                                                     // 0x00881210
#endif
#ifdef FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_PROCESSES
// agentFAM05 (2026-11-11): the per-effect custom process interface and its three processes (Ego_r / FableWin
// name sets: ??_EICustomProcessInterface@CScreenEffectPriorityStack@NScreenEffect@@, ?OnErase@CScreenFilterProcess@..@@UAEXPAUCStackEntry@23@@Z,
// ?Process@..@@UAEXMPBUCStackEntry@23@@Z, ?ResetToDefault@..@@UAEXXZ; RTTI CDisplacementProcess / CRadialBlurProcess / CScreenFilterProcess :
// ICustomProcessInterface). OnErase is slot 2 of each process vtable (agentFAM03 proof, re-verified by agentFAM05); the other slots'
// order is not proven, so only leaf bodies may use these declarations. CStackEntry / CScreenFilterEntry as in the FULL branch (the
// filter entry is the list element the filter stack erases; ?Reset@CScreenFilterEntry@..@@QAEXXZ is out of line at 0x00883AE0).
    struct CStackEntry {
        virtual ~CStackEntry();
        long curdurationcount, durationcount;
        bool fadingout;
    };
    struct CScreenFilterEntry : public CStackEntry {
        void Reset();                                                    // 0x00883AE0
    };
    class ICustomProcessInterface {
    public:
        virtual ~ICustomProcessInterface();
        virtual void Process(float, const CStackEntry*) = 0;
        virtual void OnErase(CStackEntry*) = 0;                          // slot 2
        virtual void ResetToDefault() = 0;
    };
    class CDisplacementProcess : public ICustomProcessInterface {
    public:
        virtual void OnErase(CStackEntry*);                              // slot 2 0x00882000
    };
    class CRadialBlurProcess : public ICustomProcessInterface {
    public:
        virtual void OnErase(CStackEntry*);                              // slot 2 0x008826E0
    };
    class CScreenFilterProcess : public ICustomProcessInterface {
    public:
        virtual void OnErase(CStackEntry*);                              // slot 2 0x00880F50
    };
#endif // FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_PROCESSES
};
}
#endif // full original stack opt-in
#endif
