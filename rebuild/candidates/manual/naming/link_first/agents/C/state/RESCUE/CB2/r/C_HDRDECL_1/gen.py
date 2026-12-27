import os
G='/tmp/claude-0/s/912842151751/scratchpad/wt_cb2_g/rebuild/include/engine/'; R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_HDRDECL_1/'
def ed(h,*prs):
    t=open(G+h).read(); 
    for a,b in prs:
        assert t.count(a)==1,(h,a,t.count(a)); t=t.replace(a,b)
    open(R+'inc/engine/'+h,'w').write(t)
def opt(m,txt): return f'#ifdef {m}\n{txt}#endif\n'
a='#ifdef FABLE_RETAIL_CTCCARRYING_CARRYSLOT\n'
ed('CTCCarrying.h',(a,opt('FABLE_RETAIL_CTCCARRYING_HASCARRYSLOT','''    // Opt-in (row 0x006A11B0, which defines it): Ego_r.pdb 0x006C5E40 / FableWin.pdb 0x022150C0 ?HasCarrySlot@CTCCarrying@@QBE_NJ@Z.
    // Declaration only: no layout change.
    bool HasCarrySlot(long slot) const;                      // 0x006A11B0
''')+a))
a='private:\n    bool  Sprinting; '
ed('CTCHeroSpecialMovement.h',(a,opt('FABLE_RETAIL_CTCHEROSPECIALMOVEMENT_ISAVAILABLEFORSPRINT','''    // Opt-in (row 0x007E0700, which defines it): Ego_r.pdb 0x007DC260 + FableWin.pdb 0x02772F20 ?IsAvailableForSprint@CTCHeroSpecialMovement@@QBE_NXZ.
    // Declaration only: no layout change.
    bool IsAvailableForSprint() const;                                   // 0x007E0700
''')+a))
a='#ifdef FABLE_RETAIL_CCOMBATSEQUENCEBASE_INCREMENTACTIONINDEX\n'
ed('CCombatSequenceBase.h',(a,opt('FABLE_RETAIL_CCOMBATSEQUENCEBASE_STOP','''    // Opt-in (row 0x008B0640, which defines it): Ego_r.pdb 0x008EBB40 + FableWin.pdb 0x02A385B0 ?Stop@CCombatSequenceBase@@QAEXXZ.
    // Declaration only: no layout change.
    void Stop();                                                           // 0x008B0640
''')+a))
a='protected:\n    CIntelligentPointer<const CThingGameObject> PThing;'
ed('CAIStateGroup_HoverWanderAroundThing.h',(a,opt('FABLE_RETAIL_CAISTATEGROUP_HOVERWANDERAROUNDTHING_ISCOMBATSTATEGROUP','''    // Opt-in (row 0x0090292B, which defines it): FableWin.pdb 0x02B17E09 (the only PDB name set that has it)
    // ?IsCombatStateGroup@CAIStateGroup_HoverWanderAroundThing@@UBE_NXZ. Declaration only: no layout change.
    virtual bool IsCombatStateGroup() const;                        // 0x0090292B
''')+a))
a='    void Uninitialise();   // 0x00A9D740 Ego_r.pdb / FableWin.pdb\n#endif\n'
ed('C3DAnimationManager.h',(a,a+opt('FABLE_RETAIL_C3DANIMATIONMANAGER_INITIALISE','''public:
    // Opt-in (row 0x00A9D730, which defines it): Ego_r.pdb 0x00BE13A0 + FableWin.pdb 0x0337DB20
    // ?Initialise@C3DAnimationManager@@QAEXPAVCMeshDataBank@@@Z. Declaration only: no layout change.
    void Initialise(CMeshDataBank* mesh_bank);   // 0x00A9D730
''')))
a='#ifdef FABLE_RETAIL_CTCCREATUREGENERATOR_SCRIPTTRIGGERERS\n'
ed('CTCCreatureGenerator.h',(a,opt('FABLE_RETAIL_CTCCREATUREGENERATOR_STATREGISTERCLASS','''    // Nested opt-in (row 0x00749D60, which defines it): Ego_r.pdb 0x0075BDB0 / FableWin.pdb 0x02512EB0
    // ?StatRegisterClass@CTCCreatureGenerator@@SIXXZ. Declaration only: no layout change.
    static void __fastcall StatRegisterClass();                          // 0x00749D60
''')+opt('FABLE_RETAIL_CTCCREATUREGENERATOR_AREALLCREATURESALIVE','''    // Nested opt-in (row 0x00749DC0, which defines it): Ego_r.pdb 0x0075BC90 / FableWin.pdb 0x02518E40
    // ?AreAllCreaturesAlive@CTCCreatureGenerator@@QBE_NXZ. Declaration only: no layout change.
    bool AreAllCreaturesAlive() const;                                   // 0x00749DC0
''')+a))
a='    long SummonCreatures(const C3DVector* summonCentre);\n'
ed('CTCAISummon.h',(a,a+opt('FABLE_RETAIL_CTCAISUMMON_GETNUMBERMYSUMMONLIMIT','''    // Opt-in (row 0x007FDE60, which defines it): Ego_r.pdb 0x007F9150 + FableWin.pdb 0x02794C50 ?GetNumberMySummonLimit@CTCAISummon@@QBEJXZ.
    // Declaration only: no layout change.
    long GetNumberMySummonLimit() const;                                 // 0x007FDE60
''')))
a='#ifdef FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_WEARING\n'
ed('CTCHeroAttachableAppearanceModifiers.h',(a,opt('FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_ISNAKED','''    // Retail opt-in (row 0x0089B330 CGameScriptInterface::IsHeroNaked calls it): Ego_r.pdb 0x0055B610 / FableWin.pdb 0x01E07B10
    // ?IsNaked@CTCHeroAttachableAppearanceModifiers@@QBE_NXZ, out of line in retail. Declaration only: no layout change.
    bool IsNaked() const;
''')+a))
a='    virtual ~CThingManager();\n'
ed('CThingManager.h',(a,a+opt('FABLE_RETAIL_CTHINGMANAGER_ONTHINGKILL','''    // Opt-in (row 0x0088FD90 CGameScriptInterface::SetCreatureNotReload calls it): Ego_r.pdb 0x0052AC10 / FableWin.pdb 0x01D38CF0
    // ?OnThingKill@CThingManager@@QAEXAAVCThing@@@Z, out of line in retail at 0x00520C80 (landed). Declaration only: no layout change.
    void OnThingKill(CThing& thing);                                    // 0x00520C80
''')))
a='#ifdef FABLE_RETAIL_CTHINGCREATUREBASE_SETHANDEDNESS\n'
ed('CThingCreatureBase.h',(a,opt('FABLE_RETAIL_CTHINGCREATUREBASE_UNSHEATHEDEFAULTWEAPON','''    // Opt-in (row 0x0090E590 CAIStateGroup_BanditGossip::OnReplace calls it): Ego_r.pdb 0x005408B0 / FableWin.pdb 0x01D959B0
    // ?UnsheatheDefaultWeapon@CThingCreatureBase@@QAEXXZ (public, out of line in retail at 0x00664A50, landed). Declaration only: no layout change.
public:
    void UnsheatheDefaultWeapon();                                                                                               // 0x00664A50
''')+a))
a='    virtual ~CCombatAction_GenericResponseToExplosion();\n'
ed('CCombatAction_GenericResponseToExplosion.h',(a,'''#ifndef FABLE_RETAIL_CCOMBATACTIONGENERICRESPONSETOEXPLOSION_IMPLICIT_DTOR   // opt-in (row 0x0066A670, which emits it): the implicit destructor; retail has no table store in it
'''+a+'#endif\n'))
a='    virtual ~CCreatureAction_SitDown();                                  // 0x008ABAA0\n'
ed('CCreatureAction_SitDown.h',(a,'''#ifndef FABLE_RETAIL_CCREATUREACTION_SITDOWN_IMPLICIT_DTOR   // opt-in (row 0x008ABAA0, which emits it): the implicit destructor; retail has no table store in it
'''+a+'#endif\n'))
a='private:\n    EMouseButtonControl Button;\n'
ed('CInputTypeMouseButtonEvent.h',(a,'''#ifdef FABLE_RETAIL_CINPUTTYPEMOUSEBUTTONEVENT_GETEVENTTYPE
private:
    // Opt-in (row 0x0066F060, which defines it): Ego_r.pdb 0x006767B0 + FableWin.pdb 0x0218F100
    // ?GetEventTypeFromGeneralButtonType@CInputTypeMouseButtonEvent@@ABE?AW4EInputEventType@@W4EInputButtonEventType@@@Z (private, const).
    // Needs EInputEventType declared (engine/CInputEvent.h). Declaration only: no layout change.
    EInputEventType GetEventTypeFromGeneralButtonType(EInputButtonEventType type) const;   // 0x0066F060
#endif
'''+a))
a='private:\n    void Input();                                                             // 0x004963A0\n'
ed('CFrontendGameComponent.h',(a,'''#ifdef FABLE_RETAIL_CFRONTENDGAMECOMPONENT_CHANGESELECTION
private:
    // Opt-in (row 0x00494380, which defines it): Ego_r.pdb 0x0049CFA0 + FableWin.pdb 0x01A434E0
    // ?ChangeSelection@CFrontendGameComponent@@AAE_NW4ECursorMovement@NGameComponentHelpers@@@Z (private). Declaration only: no layout change.
    bool ChangeSelection(NGameComponentHelpers::ECursorMovement movement);    // 0x00494380
#endif
'''+a))
a='#ifdef FABLE_RETAIL_CKEYREDEFINER_OVERRIDES\n'
ed('NUISystem_CKeyRedefiner.h',(a,'''#ifdef FABLE_RETAIL_CKEYREDEFINER_BUTTONCOUNTS
    // Opt-in (row 0x00557840, which defines it): Ego_r.pdb 0x005D0940 + FableWin.pdb 0x022B1FA0 ?ResetButtonCounts@CKeyRedefiner@NUISystem@@SIXXZ,
    // and the two private counters it clears. Declarations only: no layout change.
    static void FABLE_FASTCALL ResetButtonCounts();                 // 0x00557840
private:
    static long ContextButtonCount;                                 // 0x013B8ACC
    static long QuickAccessButtonCount;                             // 0x013B8AD0
public:
#endif
'''+a))
# plain static asserts keep the line number they have at HEAD (it is part of a name in the objects)
import re
for h in os.listdir(R+'inc/engine'):
    o=open(G+h).read().split('\n'); p=R+'inc/engine/'+h; t=open(p).read().split('\n')
    oi=[i for i,l in enumerate(o,1) if re.match(r'\s*FABLE_STATIC_ASSERT\(',l)]; ti=[i for i,l in enumerate(t) if re.match(r'\s*FABLE_STATIC_ASSERT\(',l)]
    assert len(oi)==len(ti),h
    for i,j in zip(oi,ti):
        assert o[i-1]==t[j]
        if i!=j+1: t[j]=t[j].replace('FABLE_STATIC_ASSERT(','FABLE_STATIC_ASSERT_AT(%d, '%i,1); print('pinned',h,i)
    open(p,'w').write('\n'.join(t))
