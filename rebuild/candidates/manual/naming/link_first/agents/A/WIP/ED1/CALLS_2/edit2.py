"""edit2.py ROOT : after rs6.py edit CALLS_2 ROOT: the three rows whose landed name came from a twin (008b0600, 004afdb0, 007f6150) take their PDB names, their callers use them"""
import subprocess,sys,re
R=sys.argv[1]+'/'; g=lambda a,d='src/compiled',s='':subprocess.run(['git','ls-files','rebuild/%s/*_%s%s.cpp'%(d,a,s)],capture_output=True,text=True).stdout.split()[0]
def rd(f): s=open(R+f,encoding='utf-8',errors='surrogateescape',newline='').read(); return s.replace('\r\n','\n'),'\r\n' if '\r\n' in s else '\n'
def wr(f,s,e='\n'): open(R+f,'w',encoding='utf-8',errors='surrogateescape',newline='').write(s.replace('\n',e))
def ed(f,*r):
    s,e=rd(f)
    for a,b in r: assert s.count(a)==1,(f,a,s.count(a)); s=s.replace(a,b)
    wr(f,s,e)
head=lambda a:subprocess.run(['git','show','HEAD:'+g(a)],capture_output=True).stdout.decode('utf-8','surrogateescape').replace('\r\n','\n')
ed('rebuild/include/engine/CCombatSequenceBase.h',('    bool IsZoneValid() const;\n','''    bool IsZoneValid() const;
#ifdef FABLE_RETAIL_CCOMBATSEQUENCEBASE_INCREMENTACTIONINDEX
    // Opt-in (E1_CALLS_2, row 0x008B0600): declaration only, no layout change. Ego_r.pdb 0x008EBAF0 (4 bytes, right before IsZoneValid, as in retail) +
    // FableWin.pdb ?IncrementActionIndex@CCombatSequenceBase@@QAEXXZ.
    void IncrementActionIndex();                                           // 0x008B0600
#endif
'''))
s,e=rd('rebuild/include/engine/CQuestManager.h'); k='    unsigned char            PMostRecentValidUsedTarget[0x8]; // +0xa8 CIntelligentPointer<CThing>\n    CCharStringData*         PMostRecentValidUsedTargetName_PStringData; // +0xb0 CCharString::PStringData\n'; assert s.count(k)==1
s=s.replace(k,k+'''#ifdef FABLE_RETAIL_CQUESTMANAGER_REMOVEALLAVAILABLEQUESTCARDS
    // Opt-in (E1_CALLS_2, rows 0x004AFDB0 / 0x00891510): declarations only, no layout change. Ego_r.pdb 0x004B6380 (20 bytes) + FableWin.pdb
    // ?RemoveAllAvailableQuestCards@CQuestManager@@QAEXXZ.
    class CQuestCard;
    void RemoveAllAvailableQuestCards();                     // 0x004AFDB0
#endif
'''); wr('rebuild/include/engine/CQuestManager.h',s,e)
wr(g('008b0600'),'''// CCombatSequenceBase::IncrementActionIndex() -- go on to the next action of the sequence
// Leaf: ?IncrementActionIndex@CCombatSequenceBase@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008B0600, 4 bytes: `inc dword ptr [ecx+0xc] ; ret`.
// Name: Ego_r.pdb and FableWin.pdb. In Ego_r's object the function (4 bytes) stands right before IsZoneValid, as here (0x008B0610); +0xc is
//   CurrentActionIndex; the only caller is CCombatManager::SetCreatureAsAttemptedToPerformedAction 0x006EA540, on the current sequence.
//   The old name CGameScriptThing::DecrementScriptCounter came from another function with the same bytes.
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE_INCREMENTACTIONINDEX
#include "engine/CCombatSequenceBase.h"

void CCombatSequenceBase::IncrementActionIndex()
{
    ++CurrentActionIndex;
}
''')
s=head('006ea540')
for a,b in(('    void OnActionPerformed();                   // 0x008B0600','    void IncrementActionIndex();                // 0x008B0600'),('sequence->OnActionPerformed();','sequence->IncrementActionIndex();'),('CCombatSequenceBase::OnActionPerformed\n','CCombatSequenceBase::IncrementActionIndex\n')): assert s.count(a)==1,a; s=s.replace(a,b)
wr(g('006ea540'),s,rd(g('006ea540'))[1])
wr(g('004afdb0'),'''// CQuestManager::RemoveAllAvailableQuestCards() -- empty the list of quest cards on offer and mark the cards for an update
// Leaf: ?RemoveAllAvailableQuestCards@CQuestManager@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004AFDB0, 20 bytes.
// Name: Ego_r.pdb (0x004B6380, 20 bytes) and FableWin.pdb. The callee 0x004B8BB0 clears a list of CQuestManager::CQuestCard; +0x58 is AvailableQuestCardTypes and
//   +0x8F QuestCardsNeedUpdating; the only caller is CGameScriptInterface::RemoveAllAvailableQuestCardsFromGuild 0x00891510, on the quest manager.
//   The old name CEngine::ChangeCameraAngle came from another function with the same bytes.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_CQUESTMANAGER_REMOVEALLAVAILABLEQUESTCARDS
#include "engine/CQuestManager.h"

void CQuestManager::RemoveAllAvailableQuestCards()
{
    ((std::_List_base<CQuestCard, std::allocator<CQuestCard> >*)AvailableQuestCardTypes)->clear();   // 0x004B8BB0
    QuestCardsNeedUpdating = true;
}
''')
s=head('00891510')
for a,b in(('struct CGuild;\n',''),('class CQuestManager;\n','#define FABLE_RETAIL_CQUESTMANAGER_REMOVEALLAVAILABLEQUESTCARDS\n#include "engine/CQuestManager.h"\n'),('extern void __fastcall Guild_RemoveAllAvailableQuestCards(CGuild* self);\n',''),('Guild_RemoveAllAvailableQuestCards(reinterpret_cast<CGuild*>(&CTBaseSingletonNoDefaultAlloc<CQuestManager>::Get()));','CTBaseSingletonNoDefaultAlloc<CQuestManager>::Get().RemoveAllAvailableQuestCards();   // 0x004AFDB0')): assert s.count(a)==1,a; s=s.replace(a,b)
wr(g('00891510'),s,rd(g('00891510'))[1])
wr(g('007f6150'),'''// CTCTargetingAI::HasThingsToNotAttack() const -- is any thing on the list that this creature must not attack
// Leaf: ?HasThingsToNotAttack@CTCTargetingAI@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007F6150, 15 bytes; ThingsToNotAttack +0x48.
// Name: Ego_r.pdb and FableWin.pdb. The neighbours are ClearAllThingsToNotAttack 0x007F6160 and IsThingValidTarget 0x007F6170, over the same list; the only caller,
//   CAIStateGroup_WanderAroundInitialPos::IsRunnable 0x00911A00, asks the TCI_TARGETING component, and the state's Update clears the list.
//   The old name CTCUserActionPointBase::IsActionPointFree came from another function with the same bytes.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCTARGETINGAI_ATTACK
#include "engine/CThing.h"
#include "engine/CTargetingDef.h"
#include "engine/CTCTargetingAI.h"

bool CTCTargetingAI::HasThingsToNotAttack() const
{
    return !ThingsToNotAttack.empty();
}
''')
s=head('00911a00'); i=s.index('struct CBaseIntelligentPointer {'); j=s.index('struct CTCWanderControl {'); k=s.index('};\n',j)+3
s=s[:i]+s[k:].lstrip('\n')
for a,b in(('const CTCWanderControl* control;','const CTCTargetingAI* control;'),('control->IsEnabled()','control->HasThingsToNotAttack()')): assert s.count(a)==1,a; s=s.replace(a,b)
s=s.replace('#include "engine/C3DVector.h"\n','#include "engine/C3DVector.h"\n#define FABLE_RETAIL_CTCTARGETINGAI_HASTHINGSTONOTATTACK\n#include "engine/CTCTargetingAI.h"\n',1)
s=s.replace("GetInterface(&c, 8) && c->IsEnabled()","GetInterface(&c, 8) && c->HasThingsToNotAttack()")
s=s.replace(' and\n//   CBaseIntelligentPointer / IS_THING_ALIVE (unused by this body); CTCWanderControl stays the landed descriptive callee class (0x007F6150).','.\n//   0x007F6150 is CTCTargetingAI::HasThingsToNotAttack (both PDBs).')
s=s.replace('bool query @ 0x007F6150 (manifest label "CTCUserActionPointBase::IsActionPointFree" is propagated across a\n// byte-identical body; kept descriptive here)','CTCTargetingAI::HasThingsToNotAttack @ 0x007F6150')
wr(g('00911a00'),s,rd(g('00911a00'))[1])
ed('rebuild/include/engine/CTCTargetingAI.h',('    void ClearAllThingsToNotAttack();                                    // 0x007F6160\n','''    void ClearAllThingsToNotAttack();                                    // 0x007F6160
#ifdef FABLE_RETAIL_CTCTARGETINGAI_HASTHINGSTONOTATTACK
    // Opt-in (E1_CALLS_2, row 0x00911A00): declaration only. Both PDBs ?HasThingsToNotAttack@CTCTargetingAI@@QBE_NXZ (in the _ATTACK branch above).
    bool HasThingsToNotAttack() const;                                   // 0x007F6150
#endif
'''))
print('edit2 done')
