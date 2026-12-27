# header edits of C_R3HDR_1: add-only, off by default; text from origin/FullDecomp-C; output in/C_R3HDR_1/hdr and q/engine (overlay of q.py)
import subprocess,os
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB4/'; G=S+'/wt_cb4_t'
def ed(h,*ins):     # (anchor line, text, 1 = after the anchor / 0 = before)
    t=subprocess.run(['git','show','origin/FullDecomp-C:rebuild/include/engine/'+h],cwd=G,capture_output=True,check=True).stdout.decode('utf-8','surrogateescape'); nl='\r\n' if '\r\n' in t else '\n'
    for a,x,after in ins:
        a=a.replace('\n',nl); x=x.replace('\n',nl); assert t.count(a)==1,(h,a,t.count(a)); t=t.replace(a,a+x if after else x+a)
    for d in (L+'in/C_R3HDR_1/hdr/',L+'q/engine/'): os.makedirs(d,exist_ok=True); open(d+h,'w',encoding='utf-8',errors='surrogateescape',newline='').write(t)
ed('CDisplayViewManager.h',('struct CViewBase;\n','#ifdef FABLE_RETAIL_CDISPLAYVIEWMANAGER_SETVIEW\nnamespace NDisplayView { class CViewBase; }\n#endif\n',1),
 ('class CDisplayViewManager {\npublic:\n','#ifdef FABLE_RETAIL_CDISPLAYVIEWMANAGER_SETVIEW\n    // Opt-in (row 0x00640050 and its four callers): Ego_r.pdb 0x006793F0 / FableWin.pdb 0x0220EF40\n    // ?SetView@CDisplayViewManager@@QAEXPAVCViewBase@NDisplayView@@@Z. Declaration only.\n    void SetView(NDisplayView::CViewBase* view);             // 0x00640050\n#endif\n',1))
ed('CDataOutputStream.h',('    void WriteStringNewLine(const CCharString& text);        // 0x00995A20 ?WriteStringNewLine@CDataOutputStream@@QAEXABVCCharString@@@Z\n    void WritePresizedString(const CCharString& text);       // 0x00995A80 ?WritePresizedString@CDataOutputStream@@QAEXABVCCharString@@@Z\n    void WriteNullTerminatedString(const CCharString& text); // 0x00995AE0 ?WriteNullTerminatedString@CDataOutputStream@@QAEXABVCCharString@@@Z\nprivate:\n',
'''#ifdef FABLE_RETAIL_CDATAOUTPUTSTREAM_WRITEMATRIX3X4
    // Opt-in (rows 0x00994070, 0x00AB9CB0, 0x00AB9EA0): Ego_r.pdb 0x00AFC190 / FableWin.pdb 0x030832D0
    // ?WriteMatrix3x4@CDataOutputStream@@QAEXABVCMatrix3x4@@@Z. Declaration only.
    void WriteMatrix3x4(const class CMatrix3x4& matrix);     // 0x00994070
#endif
#ifdef FABLE_RETAIL_CDATAOUTPUTSTREAM_COPYFROM
    // Opt-in (rows 0x00996970, 0x009D4AB0): Ego_r.pdb 0x00AFEAC0 / FableWin.pdb 0x03083640
    // ?CopyFrom@CDataOutputStream@@QAEXAAVCDataInputStream@@K@Z. Declaration only.
    void CopyFrom(class CDataInputStream& in, unsigned long size); // 0x00996970
#endif
''',0))
ed('CPlayer.h',('#ifdef FABLE_RETAIL_CPLAYER_ISTARGETLOCKED\n','''#ifdef FABLE_RETAIL_CPLAYER_SETCONTROLLEDCREATURE
    // Opt-in (rows 0x00487CF0, 0x0048A070): Ego_r.pdb 0x00493570 / FableWin.pdb 0x01ACDAE0
    // ?SetControlledCreature@CPlayer@@QAEXPAVCThingPlayerCreature@@@Z (public, out of line). Declaration only.
    void SetControlledCreature(class CThingPlayerCreature* creature);   // 0x00487CF0
#endif
#ifdef FABLE_RETAIL_CPLAYER_INITCHARACTERAS
    // Opt-in (row 0x0048A070): Ego_r.pdb 0x00495BC0 / FableWin.pdb 0x01ACBA50
    // ?InitCharacterAs@CPlayer@@QAEXABVCCharString@@@Z (public, out of line). Declaration only.
    void InitCharacterAs(const class CCharString& defName);             // 0x0048A070
#endif
''',0))
ed('CTCTavernGameCardBase.h',('class CTCTavernGameCardBase : public CTCTavernGame {\npublic:\n','''#ifdef FABLE_RETAIL_CTCTAVERNGAMECARDBASE_CTOR
    // Opt-in (constructor and deleting-destructor rows of the card games: 0x007D7520, 0x007D5AD0, 0x007D79A0, 0x007D5F10): the overrides the
    // switches below do not declare, so that a derived class's table names the function each slot of retail's table holds. Names:
    // Ego_r.pdb / FableWin.pdb. The destructor is implicit in both PDBs; its out-of-line copy is 0x007D5E80. Declarations only.
    virtual ~CTCTavernGameCardBase();                                    //  0 0x007D5E80
    virtual void OnSerialise(CPersistContext&, bool);                    //  1 0x008F0920
    virtual void OnInitialActivate();                                    //  6 0x008F1250
    virtual void FrameUpdate();                                          //  9 0x008F1D40
    virtual void LeaveGame();                                            // 30 0x008F20F0
    virtual void NewGame();                                              // 31 0x008F0930
    virtual void ReactionAndPayout();                                    // 39 0x008F09D0
    virtual CWideString GetCurrentScore();                               // 44 0x008F0A70
#ifndef FABLE_RETAIL_BLACKJACK_DEAL_PASS23
    CTCTavernGameCardBase(CThing&);                                      // 0x008F1CD0
#endif
#endif
''',1))
ed('CTCTavernGameCardPairs.h',('    CCard*              AlternateSelectedCard;                           // +0x318\n','''#ifdef FABLE_RETAIL_CTCTAVERNGAMECARDPAIRS_CTOR
    // Opt-in (rows 0x007D7520 / 0x007D79A0): the overrides of vtable 0x0126F6FC that no switch above declares (Ego_r.pdb / FableWin.pdb names).
    // Needs TEST_CONSTRUCTION, RANDOM_PASS29, CARDSMAINGAME and ROUND_OVERRIDES for the rest. Declarations only.
    virtual void OnSerialise(CPersistContext&, bool);                    //  1 0x007D6830
    virtual CCharString GetClassTypeName() const;                        // 22 0x007D7980
    virtual void LeaveGame();                                            // 30 0x007D5F60
    virtual bool UpdateValues();                                         // 40 0x007D6F70
    virtual CWideString GetBestScore();                                  // 43 0x007D6560
    virtual CWideString GetCurrentScore();                               // 44 0x007D6670
    virtual CWideString GetRequiredScore();                              // 45 0x007D6720
    virtual void CardsFinishedMoving();                                  // 53 0x007D6260
    virtual long GetCardOrder();                                         // 57 0x007D5F90
    virtual void ShuffleCards();                                         // 60 0x007D71E0
#endif
''',0))
new='''#ifndef FABLE_ENGINE_CTCTAVERNGAMECARDSORTING_H
#define FABLE_ENGINE_CTCTAVERNGAMECARDSORTING_H
// CTCTavernGameCardSorting (rows 0x007D5AD0 / 0x007D5F10): the card-sorting game (RTTI vtable 0x0126F5B4). Layout: members, order and
// spelling from Ego_r.pdb (struct_layouts_egor.tsv), at retail = PDB - 0x20 (the card base is 0x318 in retail): TimeLimitNumRoundsToWin
// +0x318, TimeLimitBestNumRounds +0x31C. Names of the constructor and the overrides: Ego_r.pdb and FableWin.pdb; slots read from the table. The base's own overrides need FABLE_RETAIL_CTCTAVERNGAMECARDBASE_CTOR,
// _ENTERGAME, _NEWROUND, _ENDROUND and _QUITMIDGAME. Declarations only.
#include <stddef.h>
#include "rebuild_abi.h"
#include "engine/CTCTavernGameCardBase.h"
class CTCTavernGameCardSorting : public CTCTavernGameCardBase {
public:
    CTCTavernGameCardSorting(CThing&);                                   // 0x007D5AD0
    virtual void OnSerialise(CPersistContext&, bool);                    //  1 0x007D56D0
    virtual CCharString GetClassTypeName() const;                        // 22 0x007D5EF0
    virtual void EnterGame();                                            // 29 0x007D4E30
    virtual void LeaveGame();                                            // 30 0x007D4DE0
    virtual void NewGame();                                              // 31 0x007D4ED0
    virtual void NewRound();                                             // 32 0x007D5A00
    virtual void EndRound();                                             // 33 0x007D4F40
    virtual bool UpdateValues();                                         // 40 0x007D5730
    virtual CWideString GetBestScore();                                  // 43 0x007D5290
    virtual CWideString GetCurrentScore();                               // 44 0x007D53A0
    virtual CWideString GetRequiredScore();                              // 45 0x007D5450
    virtual CWideString GetAdditionalInfo();                             // 46 0x007D5560
    virtual void CardsMainGame();                                        // 56 0x007D5070
    virtual long GetCardOrder();                                         // 57 0x007D4E10
    virtual bool SelectCard();                                           // 59 0x007D5890
    long                TimeLimitNumRoundsToWin;                         // +0x318
    long                TimeLimitBestNumRounds;                          // +0x31c
};
FABLE_STATIC_ASSERT_AT(1, offsetof(CTCTavernGameCardSorting, TimeLimitNumRoundsToWin) == 0x318);
#endif
'''
for d in (L+'in/C_R3HDR_1/hdr/',L+'q/engine/'): open(d+'CTCTavernGameCardSorting.h','w').write(new)

ed('CDefinitionManager.h',('    class CDefClassInfo {\n    public:\n','#ifdef FABLE_RETAIL_CDEFINITIONMANAGER_CLASSINFO_PUBLIC\npublic:   // Opt-in (rows 0x009B77B0, 0x009B91F0, 0x009B9490): the element type of the STLport algorithms over DefClassInfo. No layout change.\n#endif\n',0),
 ('        CArray<unsigned long> GlobalIndices;                             // +0x08\n    };\n','#ifdef FABLE_RETAIL_CDEFINITIONMANAGER_CLASSINFO_PUBLIC\nprotected:\n#endif\n',1))

ed('NTCScriptedControl_CActionTalkBase.h',('#ifdef FABLE_RETAIL_CACTIONTALKBASE_DEFAULTCAMERATAGS\n','''#ifdef FABLE_RETAIL_CACTIONTALKBASE_GLOBALUSECAMERATAGS
    // Opt-in (row 0x0088E500): FableWin.pdb 0x02A8AA80 ?SetGlobalUseCameraTags@CActionTalkBase@NTCScriptedControl@@SIX_N@Z, public
    // static, inline in retail; the private static flag (Ego_d.pdb) is at 0x01380C30. No layout change.
public:
    static void FABLE_FASTCALL SetGlobalUseCameraTags(bool use) { GlobalUseCameraTags = use; }
private:
    static bool GlobalUseCameraTags;                                    // 0x01380C30
protected:
#endif
''',0))
