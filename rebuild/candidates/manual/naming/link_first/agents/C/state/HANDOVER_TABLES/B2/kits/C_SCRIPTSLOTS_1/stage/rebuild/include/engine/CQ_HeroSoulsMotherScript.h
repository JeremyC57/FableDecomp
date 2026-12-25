#ifndef FABLE_ENGINE_CQ_HEROSOULSMOTHERSCRIPT_H
#define FABLE_ENGINE_CQ_HEROSOULSMOTHERSCRIPT_H
// NScript::CQ_HeroSoulsMotherScript and its entity CHS_Screamer (new header, C_SCRIPTNAMES_1).
// Layout: Ego_r.pdb (struct_layouts_egor.tsv, 132 bytes) at retail offsets = PDB - 0x14 up to csargs (retail CLevelScriptBase is 0x48), then
// the 12-byte STLport map (PDB 16): PlayedMotherCS +0x48, csargs +0x4c, ScreamersAlive +0x58, BarToFill +0x5c, BarID +0x60,
// QuestStartScreened +0x64, GotSuperScreamer +0x65, NewSuperScreamerTimer +0x68, sizeof 0x6c (the landed Alloc 0x00D84AF0 news 0x6c bytes).
// Methods: Ego_r.pdb and FableWin.pdb ?<Name>@CQ_HeroSoulsMotherScript@NScript@@: RegisterMain 0x00D834E0, Main 0x00D835D0, Init 0x00D83470,
// OnPersist 0x00D835A0 (public virtual), CreateScreamers 0x00D84630, PlayCutscene 0x00D848D0.
// CHS_Screamer (Ego_r.pdb, 44 bytes): ParentClass +0x14, PMasterData +0x18, SuperScreamer +0x1c, SuperScreamerEffect +0x20.
#ifndef FABLE_RETAIL_NSCRIPT
#error engine/CQ_HeroSoulsMotherScript.h is the retail NScript model: define FABLE_RETAIL_NSCRIPT before including it
#else
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CLevelScriptBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CTimer.h"
#include "stlport/fable_map.h"
class CScriptDataBase;
class CPersistContext;
namespace NScript {
class CQ_SunnyvaleMasterData;
class CQ_HeroSoulsMotherScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
public:
    CQ_HeroSoulsMotherScript(CScriptDataBase* data, CGameScriptInterfaceBase& game);
    static CScriptBase* FABLE_FASTCALL Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game);   // 0x00D84AF0
    virtual void RegisterMain();                                         // 0x00D834E0
    virtual void Main();                                                 // 0x00D835D0
    virtual void Init();                                                 // 0x00D83470
    virtual void OnPersist(CPersistContext&);                            // 0x00D835A0
    void CreateScreamers();                                              // 0x00D84630
    void PlayCutscene(CCharString);                                      // 0x00D848D0
    bool PlayedMotherCS;                                                 // +0x48
    std::map<CCharString, CCharString> csargs;                           // +0x4c
    long ScreamersAlive;                                                 // +0x58
    float BarToFill;                                                     // +0x5c
    long BarID;                                                          // +0x60
    bool QuestStartScreened;                                             // +0x64
    bool GotSuperScreamer;                                               // +0x65
    CTimer NewSuperScreamerTimer;                                        // +0x68
    class CSummonerToKill;
    class CHS_Screamer : public CEntityScriptBase {
#ifdef FABLE_RETAIL_CQ_HEROSOULSMOTHERSCRIPT_CHS_SCREAMER_CTOR
    // Opt-in (row 0x00D83E60): the constructor that Alloc has in line; Ego_r.pdb and FableWin.pdb ??0CHS_Screamer@CQ_HeroSoulsMotherScript@NScript@@.
public:
    CHS_Screamer(CQ_HeroSoulsMotherScript& parent, CScriptDataBase* data, const CScriptThing& me)
        : CEntityScriptBase(*parent.Game, me), ParentClass(parent) { PMasterData = (CQ_SunnyvaleMasterData*)data; }
#endif
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_HeroSoulsMotherScript&, CScriptDataBase*, const CScriptThing&);   // 0x00D83E60
        virtual CScriptBase* GetParentScript() const;                    // 0x00D83F00
        CQ_SunnyvaleMasterData* GetMasterData();
    protected:
        CQ_HeroSoulsMotherScript& ParentClass;                           // +0x14
        CQ_SunnyvaleMasterData* PMasterData;                             // +0x18
    private:
        bool SuperScreamer;                                              // +0x1c
        CScriptThing SuperScreamerEffect;                                // +0x20
        virtual void Init();                                             // 0x00D83F10
        virtual void OnPredicateFail();                                  // 0x00D83F20
        virtual void Main();                                             // 0x00D83FA0
    };
};
}
FABLE_STATIC_ASSERT_AT(61, sizeof(NScript::CQ_HeroSoulsMotherScript) == 0x6c);
FABLE_STATIC_ASSERT_AT(62, sizeof(NScript::CQ_HeroSoulsMotherScript::CHS_Screamer) == 0x2c);

#endif // FABLE_RETAIL_NSCRIPT
#endif // FABLE_ENGINE_CQ_HEROSOULSMOTHERSCRIPT_H
