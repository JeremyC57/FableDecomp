#ifndef FABLE_ENGINE_NPLAYERGUI_CDRAWQUESTINFO_H
#define FABLE_ENGINE_NPLAYERGUI_CDRAWQUESTINFO_H
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CRGBColour.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CIntelligentPointer.h"
#ifdef FABLE_RETAIL_QUEST_HANDLE_DTOR_PASS33
// The destructor of MiniGameBar calls the shared handle-vector destructor
// while expanding the vector<long> destructor for ExtraElements.
namespace std {
template<> vector<CEnginePrimitiveHandle>::~vector();
}
#endif
class CThingPhysical;
#ifdef FABLE_RETAIL_CDRAWQUESTINFO_COUNTER
class CCounter;
#endif
class C2DVector; class CEnginePrimitivePrepareInfo;
#ifdef FABLE_RETAIL_CDRAWQUESTINFO_ADD_ELEMENTS
class CTimer;
#endif
#ifdef FABLE_RETAIL_CDRAWQUESTINFO_DRAWMINIGAMEINFO
class C2DBoxF;
#endif
enum EMiniGameType {MINIGAME_NONE=0, MINIGAME_FISHING=1, MINIGAME_DIGGING=2, MINIGAME_PICKPOCKET=3, MINIGAME_PICKLOCK=4, MINIGAME_STEAL=5, MINIGAME_TROPHY=6, MINIGAME_ORACLE=7};
namespace NPlayerGui {
// Layout: donor CDrawQuestInfo116 shrinks to92 with retail vector/list sizes.
// Native nested element constructor00656caa and DrawAt00651273 prove40-byte tail.
class CDrawQuestInfo : public CDrawBase {
#ifdef FABLE_RETAIL_QUEST_MANAGER_DEACTIVATE
public:
    void RemoveElementsFromScript(long id);
#endif
public:
#ifdef FABLE_RETAIL_CDRAWQUESTINFO_CTOR_PASS23
// Both original PDBs, public original constructor; fixture normal lifetimes.
 CDrawQuestInfo(CPlayerGui&,std::vector<CDrawBase*>&);
#endif
#ifdef FABLE_RETAIL_CDRAWQUESTINFO_HP28_VIRTUALS
    // HP28 opt-in (2026-11-30, R520-1 / RHP15-6; for the ctor 0x0064F659's ??_7CDrawQuestInfo@NPlayerGui@@6B@, retail 0x0125A688): the one
    // CDrawBase virtual the class overrides, Ego_r.pdb / FableWin.pdb ?ClearPrimitivesIfNecessary@CDrawQuestInfo@NPlayerGui@@UAEXXZ (retail
    // vftable slot 0 = 0x00644D0E; slot 1 = 0x00442760 stays CDrawBase::ClearPrimitives; rtti-vtables-full.tsv). The slot order is CDrawBase's:
    // define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_VSLOTS for retail's. Declaration only; no layout change.
    virtual void ClearPrimitivesIfNecessary();                           // 0x00644D0E (slot 0)
#endif
#ifdef FABLE_RETAIL_QUEST_REMOVE_THING_PASS33
    // Ego_r at 0068F590 and 0068F5F0, and the same public members in FableWin.
    void RemoveElement(long id);
    void RemoveElementsForThing(const CThing& thing);
#endif
    enum EElementType {QUEST_INFO_ELEMENT_NONE=0, QUEST_INFO_ELEMENT_BAR=1, QUEST_INFO_ELEMENT_TIMER=2, QUEST_INFO_ELEMENT_COUNTER=3, QUEST_INFO_ELEMENT_COUNTER_LIST=4, QUEST_INFO_ELEMENT_COUNTER_TICK=5, QUEST_INFO_ELEMENT_MINIGAME_BAR=6};
    class CQuestInfoElement {
    public:
#if defined(FABLE_RETAIL_CDRAWQUESTINFO_CTOR_PASS23) || defined(FABLE_RETAIL_CDRAWQUESTINFO_ELEMENT_CTOR)   // _ELEMENT_CTOR: kit C_UITABLES_3, the constructor alone
        // Both original PDBs: user constructor takes Scale.
        CQuestInfoElement(float);
#endif
        virtual float DrawAt(const C2DVector&,const CEnginePrimitivePrepareInfo&)=0;
        virtual bool Update();
        virtual void Clear();
        virtual EElementType GetType() const=0;
        long ID,ScriptID;
        float Scale;
        std::vector<CEnginePrimitiveHandle> PrimitiveHandles;
    };
#ifdef FABLE_RETAIL_CDRAWQUESTINFO_COUNTER
    // Retail opt-in (Codex2026-11-10): both PDB nested class types, native fields1c..28.
    class CQuestInfoElementCounter : public CQuestInfoElement {
    public:
#ifdef FABLE_RETAIL_QUEST_INFO_ADD_PASS33
        CQuestInfoElementCounter(const CCounter& counter, long graphic, float scale);
        CQuestInfoElementCounter(long graphic, long maximum, float scale);
#endif
#if defined(FABLE_RETAIL_CDRAWQUESTINFO_ADDCOUNTER_SPRITE) && !defined(FABLE_RETAIL_QUEST_INFO_ADD_PASS33)
        CQuestInfoElementCounter(long graphic, long maximum, float scale);   // 0x00656BD8 (see FABLE_RETAIL_CDRAWQUESTINFO_ADDCOUNTER_SPRITE)
#endif
        virtual float DrawAt(const C2DVector&,const CEnginePrimitivePrepareInfo&);
        virtual EElementType GetType()const;
        const class ::CCounter* PCounter;
        long Graphic,Value,MaxValue;
    };
#endif
    // Ego_r donor Value32..PThing61, native0064fdb4 Value1c..PThing39.
    class CQuestInfoElementBar : public CQuestInfoElement {
    public:
#ifdef FABLE_RETAIL_CDRAWQUESTINFO_CTOR_PASS23
        // Original value-bar constructor in both player_gui_draw_modules.obj donors.
        CQuestInfoElementBar(float,float,const CRGBColour&,const CRGBColour&,long,long,float);
#endif
#ifdef FABLE_RETAIL_CDRAWQUESTINFO_ADDBARHEALTH
        // Opt-in (kit LF6_BARHEALTH_1, row 0x0064F885 AddBarHealth): the thing-tracking bar constructor, Ego_r.pdb + FableWin.pdb
        // ??0CQuestInfoElementBar@CDrawQuestInfo@NPlayerGui@@QAE@ABVCThingPhysical@@ABVCRGBColour@@JM@Z (public; retail 0x0064A450).
        // Declaration only: no layout change.
        CQuestInfoElementBar(const CThingPhysical& thing, const CRGBColour& colour, long graphic, float scale);   // 0x0064A450
#endif
        virtual float DrawAt(const C2DVector&,const CEnginePrimitivePrepareInfo&);
        virtual bool Update();
        virtual EElementType GetType() const;
        float Value,MaxValue,MinValue;
        CRGBColour Colour,FadeColour;
        long Graphic1,Graphic2;
        bool ThingValid;
        CIntelligentPointer<const CThingPhysical> PThing;
        // Native constructor00656b91/94/97 initializes UID48/4c and map50.
#ifdef _MSC_VER
        unsigned __int64 ThingUID;
#else
        unsigned long long ThingUID;
#endif
        long ThingMapNumber;
    };
#ifdef FABLE_RETAIL_CDRAWQUESTINFO_ELEMENTS
    // Per-TU opt-in (agentFAM01 2026-11-11, rows 0x00654B4F..0x00654C8F): the other PDB nested element classes (FableWin.pdb
    // CCountedPointer<NPlayerGui::CDrawQuestInfo::CQuestInfoElementTimer / CounterList / Tick> members; the converting copy ctors
    // ??$?0VCQuestInfoElementTimer@CDrawQuestInfo@NPlayerGui@@@?$CCountedPointer@VCQuestInfoElement@CDrawQuestInfo@NPlayerGui@@@@...).
    // Members are Ego_r.pdb's (Timer: TimerIndex, Graphic; CounterList: Graphic, Value, MaxValue; Tick: Graphic, Text, Ticked); single
    // inheritance from CQuestInfoElement at +0 (the retail converting ctors copy the pointer unadjusted). Default path unchanged.
    class CQuestInfoElementTimer : public CQuestInfoElement {
    public:
#ifdef FABLE_RETAIL_CDRAWQUESTINFO_TIMER_CTOR   // opt-in (kit C_UITABLES_3): Ego_r.pdb / FableWin.pdb, 0x0064A4E9
        CQuestInfoElementTimer(const CTimer& timer, long graphic, float scale);
#endif
        virtual float DrawAt(const C2DVector&,const CEnginePrimitivePrepareInfo&);
        virtual EElementType GetType() const;
        long TimerIndex,Graphic;
    };
    class CQuestInfoElementCounterList : public CQuestInfoElement {
    public:
#ifdef FABLE_RETAIL_CDRAWQUESTINFO_COUNTERLIST_CTOR
        // P4A_VFT1 opt-in (2026-12-16, row 0x00656C0A): Ego_r.pdb / FableWin.pdb public
        // ??0CQuestInfoElementCounterList@CDrawQuestInfo@NPlayerGui@@QAE@JJM@Z (Ego_r 0x0069907D, FableWin 0x020EAA8E); the
        // arguments land in Graphic (+0x1c) and MaxValue (+0x24), Value is zeroed. Declaration only: no layout change.
        CQuestInfoElementCounterList(long graphic, long maxValue, float scale);
#endif
        virtual float DrawAt(const C2DVector&,const CEnginePrimitivePrepareInfo&);
        virtual EElementType GetType() const;
        long Graphic,Value,MaxValue;
    };
    class CQuestInfoElementTick : public CQuestInfoElement {
    public:
#ifdef FABLE_RETAIL_CDRAWQUESTINFO_CTOR_PASS23
        // Both original public overloads; graphic constructor native00656c3c.
        CQuestInfoElementTick(long,bool,float);
        CQuestInfoElementTick(const CWideString&,bool,float);
#endif
        virtual float DrawAt(const C2DVector&,const CEnginePrimitivePrepareInfo&);
        virtual EElementType GetType() const;
        long Graphic;
        CWideString Text;
        bool Ticked;
    };
#endif
#ifdef FABLE_RETAIL_QUEST_BAR_DTOR_PASS33
    void RemoveElement(long id);
#endif
    class CQuestInfoElementMiniGameBar : public CQuestInfoElement {
    public:
#ifdef FABLE_RETAIL_QUEST_BAR_DTOR_PASS33
        ~CQuestInfoElementMiniGameBar();
#endif
        virtual float DrawAt(const C2DVector&,const CEnginePrimitivePrepareInfo&);
        virtual bool Update();
        virtual EElementType GetType() const;
        EMiniGameType Type;
#ifdef FABLE_RETAIL_QUEST_INFO_ADD_PASS33
        CQuestInfoElementMiniGameBar(EMiniGameType type);
#endif
        float Percentage;
        CRGBColour Colour,FadeColour;
        bool Updatable;
        long Graphic;
        std::vector<long> ExtraElements;
    };
#ifdef FABLE_RETAIL_CDRAWQUESTINFO_ORACLESYMBOLS
    // Retail opt-in (chunk Q2, row 0x007E6750 CTCOracleMinigame::FrameUpdate): Ego_r.pdb ?OracleSymbolSize@CDrawQuestInfo@NPlayerGui@@QAEJXZ
    // (retail 0x00647308: counts the OracleSymbols list +0x40), ?OracleSymbolPopBack@..QAEXXZ (0x006463E1) / ?OracleSymbolPopFront@..QAEXXZ
    // (0x006463F0: `if (!OracleSymbols.empty())` jmp list::pop_front 0x00655A2E; Ego_r defines PopBack then PopFront, as retail) and
    // ?DisplayMiniGameInfo@..QAEX_NW4EMiniGameType@@J@Z (0x00654593). Declarations only: no layout change.
public:
    long OracleSymbolSize();                                             // 0x00647308
    void OracleSymbolPopBack();                                          // 0x006463E1
    void OracleSymbolPopFront();                                         // 0x006463F0
    void DisplayMiniGameInfo(bool, EMiniGameType, long);                 // 0x00654593
#endif
#ifdef FABLE_RETAIL_CDRAWQUESTINFO_ORACLESYMBOLPUSHBACK
    // Retail opt-in (NF95, row 0x0064A3A1 OracleSymbolPushBack, queue q11225): Ego_r.pdb / FableWin.pdb
    // ?OracleSymbolPushBack@CDrawQuestInfo@NPlayerGui@@QAEXABVCCharString@@@Z (0x0064A3A1, landed) and
    // ?GetScriptSpriteBySymbol@CDrawQuestInfo@NPlayerGui@@QBEJABVCCharString@@@Z (public const; 0x0064A37B, landed under that leaf).
    // Declarations only: no layout change.
public:
    void OracleSymbolPushBack(const CCharString& symbol);               // 0x0064A3A1
    long GetScriptSpriteBySymbol(const CCharString& symbol) const;     // 0x0064A37B
#endif
#ifdef FABLE_RETAIL_CDRAWQUESTINFO_UPDATEMINIGAME
    // Retail opt-in (chunk Q22, row 0x00649E8B CDrawFishingGame::Draw): Ego_r.pdb / FableWin.pdb
    // ?UpdateMiniGame@CDrawQuestInfo@NPlayerGui@@QAEXMJJ@Z (retail 0x00644EFD, landed) and ?UpdateMiniGame@..QAEXABVCRGBColour@@@Z
    // (retail 0x00644F85, landed); parameter names as the landed bodies. Declarations only: no layout change.
public:
    void UpdateMiniGame(float percentage, long value, long maxValue);   // 0x00644EFD
    void UpdateMiniGame(const CRGBColour& colour);                       // 0x00644F85
#endif
#ifdef FABLE_RETAIL_CDRAWQUESTINFO_MINIGAMETYPE
    // Opt-in (chunk 2056 scout, row 0x0048E78E CSubtitleRenderer::DrawButtonGraphics): Ego_r.pdb / FableWin.pdb
    // ?GetMiniGameType@CDrawQuestInfo@NPlayerGui@@QBE?AW4EMiniGameType@@XZ (public const), out of line in retail at 0x00644D54 (the row:
    // `mov ecx,[PlayerGui+1C8h] ; call 0x00644D54 ; cmp eax,1`, 0x0048F081..0x0048F09A; also DrawButtonText 0x0048FE2D). Declaration only.
public:
    EMiniGameType GetMiniGameType() const;                               // 0x00644D54
#endif
private:
#ifdef FABLE_RETAIL_CDRAWQUESTINFO_DRAWORACLESYMBOLS_DECL
public:
    // Ego_r.pdb / FableWin.pdb ?DrawOracleSymbols@CDrawQuestInfo@NPlayerGui@@QAEXABVCEnginePrimitivePrepareInfo@@@Z. Declaration only.
    void DrawOracleSymbols(const CEnginePrimitivePrepareInfo& info);     // 0x0064F6DC
private:
#endif
#ifdef FABLE_RETAIL_CDRAWQUESTINFO_DRAW
    // Retail opt-in (wfA2, row 0x00439070 CPlayerGui::DrawPreparePrimitivesForEngine): Ego_r.pdb / FableWin.pdb
    // ?Draw@CDrawQuestInfo@NPlayerGui@@QAEXABVCEnginePrimitivePrepareInfo@@_N@Z (retail 0x00654438, landed) and
    // ?DrawMiniGameInfo@CDrawQuestInfo@NPlayerGui@@QAEXABVCEnginePrimitivePrepareInfo@@@Z (retail 0x0064D404), both called out of line on
    // PDrawQuestInfo +0x1C8. Declarations only: no layout change.
public:
    void Draw(const CEnginePrimitivePrepareInfo& info, bool);            // 0x00654438
    void DrawMiniGameInfo(const CEnginePrimitivePrepareInfo& info);      // 0x0064D404
private:
#endif
#ifdef FABLE_RETAIL_CDRAWQUESTINFO_DRAWMINIGAMEINFO
    // Opt-in (hand3c, row 0x0064D404 DrawMiniGameInfo): Ego_r.pdb / FableWin.pdb ?DrawBox@CDrawQuestInfo@NPlayerGui@@QAEXABVCEnginePrimitive
    // PrepareInfo@@ABVC2DBoxF@@@Z (0x00643EB2, landed) and ?GetElementByIndex@CDrawQuestInfo@NPlayerGui@@QBEPAVCQuestInfoElement@12@J@Z
    // (0x00644FC5, landed), both public and called out of line. Declarations only: no layout change.
public:
    void DrawBox(const CEnginePrimitivePrepareInfo& info, const C2DBoxF& box);   // 0x00643EB2
    CQuestInfoElement* GetElementByIndex(long index) const;              // 0x00644FC5
private:
#endif
#ifdef FABLE_RETAIL_QUEST_INFO_ADD_PASS33
public:
    long AddBar(float maximum, float minimum, const CRGBColour& colour, const CRGBColour& fadeColour,
                const CCharString& first, const CCharString& second, float scale);
    long AddCounter(const CCounter& counter, const CCharString& symbol, float scale);
    long AddTick(EGameAction action, bool ticked, float scale);
    long AddMiniGameBar(EMiniGameType type, long data);
private:
#endif
#ifdef FABLE_RETAIL_CDRAWQUESTINFO_ADD_ELEMENTS
    // Opt-in (rows 0x0064F93F, 0x0064FA77, 0x0064FADF): ?AddTimer@CDrawQuestInfo@NPlayerGui@@QAEJABVCTimer@@ABVCCharString@@M@Z,
    // ?AddCounterList@CDrawQuestInfo@NPlayerGui@@QAEJABVCCharString@@JM@Z and ?AddTick@CDrawQuestInfo@NPlayerGui@@QAEJABVCCharString@@_NM@Z, public.
    // Declarations only: no layout change.
public:
    long AddTimer(const CTimer& timer, const CCharString& symbol, float scale);          // 0x0064F93F
    long AddCounterList(const CCharString& symbol, long maximum, float scale);           // 0x0064FA77
    long AddTick(const CCharString& symbol, bool ticked, float scale);                   // 0x0064FADF
private:
#endif
#ifdef FABLE_RETAIL_CDRAWQUESTINFO_ADDCOUNTER_SPRITE
    // Opt-in (row 0x0064FA0F, kit LF2_QUESTCOUNTER_1): the sprite-symbol AddCounter overload, Ego_r.pdb + FableWin.pdb
    // ?AddCounter@CDrawQuestInfo@NPlayerGui@@QAEJABVCCharString@@JM@Z (public), and the element constructor it calls, ??0CQuestInfoElementCounter@
    // CDrawQuestInfo@NPlayerGui@@QAE@JJM@Z (0x00656BD8; declared in CQuestInfoElementCounter under this opt-in too). Declarations only;
    // it also takes the out-of-line ~CCountedPointer<CQuestInfoElement> declaration at the end of this header (retail 0x0043E1C0).
public:
    long AddCounter(const CCharString& symbol, long maximum, float scale);   // 0x0064FA0F
private:
#endif
#ifdef FABLE_RETAIL_CDRAWQUESTINFO_ADDBARHEALTH
    // Opt-in (kit LF6_BARHEALTH_1, row 0x0064F885): Ego_r.pdb + FableWin.pdb
    // ?AddBarHealth@CDrawQuestInfo@NPlayerGui@@QAEJABVCThingPhysical@@ABVCRGBColour@@ABVCCharString@@M@Z (public). Declaration only.
public:
    long AddBarHealth(const CThingPhysical& thing, const CRGBColour& colour, const CCharString& symbol, float scale);   // 0x0064F885
private:
#endif
#ifdef FABLE_RETAIL_CDRAWQUESTINFO_UPDATETIMER
    // Opt-in (row 0x00643F79): public in Ego_r.pdb and FableWin.pdb; the body is empty. Declaration only.
public:
    void UpdateTimer(long id, float time);                               // 0x00643F79
private:
#endif
#ifdef FABLE_RETAIL_CDRAWQUESTINFO_ADDELEMENT
    void AddElement(CCountedPointer<CQuestInfoElement> pelement);
#endif
#ifdef FABLE_RETAIL_PLAYER_GUI_UNIT
    // Opt-in (account C, 2026-12-27, kit C_PGUI_1): both functions, and the data GuiMode .. OraclePrimitiveHandles, are public in the class records of
    // Ego_r.pdb and FableWin.pdb; Name, Text and Elements are private there.
public:
    void Clear();                                                        // 0x00647319
    void Update();                                                       // 0x0064A32E
#endif
#ifdef FABLE_RETAIL_CDRAWQUESTINFO_HP28_GUIMODE
    // HP28 opt-in (2026-11-30, F520-1; for the ctor 0x0064F659, whose `mov [esi+28h],ebx` is GuiMode's mem-initializer): Ego_r.pdb's type
    // of CDrawQuestInfo::GuiMode, EPlayerGuiMode (struct_layouts_egor.tsv), in the same 4 bytes at +0x28. The includer declares the enum
    // (engine/CPlayerGui.h with FABLE_RETAIL_CPLAYERGUI_GUIMODE or _MEMBERS). Same layout; the default branch is unchanged.
    EPlayerGuiMode GuiMode;
#else
    unsigned char GuiMode[4];
#endif
    float FadeInTimer,MiniModeTimer;
    bool MiniMode;
    long FramesUntilMiniMode,MiniGameElementIndex;
    std::list<long> OracleSymbols;
    std::vector<CEnginePrimitiveHandle> OraclePrimitiveHandles;
#ifdef FABLE_RETAIL_PLAYER_GUI_UNIT
private:
#endif
    CWideString Name,Text;
    std::list<CCountedPointer<CQuestInfoElement> > Elements;
};
FABLE_STATIC_ASSERT_AT(131, sizeof(CDrawQuestInfo::CQuestInfoElementMiniGameBar)==0x40);
FABLE_STATIC_ASSERT_AT(132, sizeof(CDrawQuestInfo::CQuestInfoElementBar)==0x58);
FABLE_STATIC_ASSERT_AT(133, sizeof(CDrawQuestInfo)==0x5c);
}
#if defined(FABLE_RETAIL_QUEST_INFO_ADD_PASS33) || defined(FABLE_RETAIL_CDRAWQUESTINFO_ADDCOUNTER_SPRITE) || defined(FABLE_RETAIL_CDRAWQUESTINFO_ADD_ELEMENTS)
// Base-element counted copies share the out-of-line destructor 0043e1c0.
template<> CCountedPointer<NPlayerGui::CDrawQuestInfo::CQuestInfoElement>::~CCountedPointer();
#endif
#endif
