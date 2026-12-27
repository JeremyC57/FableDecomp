import os,sys
L=os.environ['L'];import glob
E=glob.glob(L+'/v12/kt/head_*')[0]+'/rebuild/include/engine/'; O=L+'/v12/o7/inc/engine/'
def ed(f,*rep):
    b=open(E+f,'rb').read(); crlf=b'\r\n' in b; t=b.decode('latin-1').replace('\r\n','\n')
    for old,new in rep:
        assert t.count(old)==1,(f,t.count(old),old[:60]); t=t.replace(old,new)
    open(O+f,'wb').write(t.replace('\n','\r\n' if crlf else '\n').encode('latin-1'))
ed('CTCGold.h',("    long GetGold() const;       ","""#ifdef FABLE_RETAIL_CTCGOLD_ADDGOLD
    // Opt-in (account C, row 0x0089DC70 CGameScriptInterface::EntityGiveGold): ?AddGold@CTCGold@@QAEXJ@Z is a function symbol of
    // FableWin.pdb and Ego_d.pdb (Ego_r.pdb and Fable.exe have none); expanded at 0x0089DCBD..0x0089DCC6. No layout change.
    void AddGold(long gold) { Gold += gold; }
#endif
    long GetGold() const;       """))
ed('CTCTargetingBase.h',("protected:bool ScriptOverrideIgnoreEverything;unsigned char PNearest","""#ifdef FABLE_RETAIL_CTCTARGETINGBASE_SCRIPTOVERRIDE
// Opt-in (account C, row 0x0089D970 CGameScriptInterface::EntityResetForceToLookAt): ?SetPScriptOverrideInterestingThing@CTCTargetingBase@@QAEXPAVCThing@@@Z
// (Ego_r.pdb / FableWin.pdb, out of line at 0x007F5890) and ?SetScriptOverrideIgnoreEverything@CTCTargetingBase@@QAEX_N@Z (a function symbol of
// FableWin.pdb and Ego_d.pdb; expanded at 0x0089D9C3, `mov byte ptr [esi+0Ch],0`). No layout change.
public: void SetPScriptOverrideInterestingThing(CThing* thing);          // 0x007F5890
public: void SetScriptOverrideIgnoreEverything(bool ignore) { ScriptOverrideIgnoreEverything = ignore; }
#endif
protected:bool ScriptOverrideIgnoreEverything;unsigned char PNearest"""))
ed('CTCTavernTable.h',("""#ifdef FABLE_RETAIL_CTCTAVERNTABLE_GETSEAT
    // Retail opt-in (wf12""","""#ifdef FABLE_RETAIL_CTCTAVERNTABLE_SETAVAILABLEFORUSE
    // Opt-in (account C, row 0x008A1890 CGameScriptInterface::SetTavernTableAvailableForUse; needs FABLE_RETAIL_CTCTAVERNTABLE_FULL_LAYOUT):
    // ?SetAvailableForUse@CTCTavernTable@@QAEX_N@Z is a function symbol of FableWin.pdb and Ego_d.pdb; expanded at 0x008A18E2. No layout change.
    void SetAvailableForUse(bool available) { AvailableForUse = available; }
#endif
#ifdef FABLE_RETAIL_CTCTAVERNTABLE_GETSEAT
    // Retail opt-in (wf12"""))
ed('CScriptConversationManager.h',("""class CThing;
class CCharString;
#endif
class CScriptConversationManager {""","""class CThing;
class CCharString;
#endif
#ifdef FABLE_RETAIL_CSCRIPTCONVERSATIONMANAGER_ADDPERSONTOCONVERSATION
class CThing;
#endif
class CScriptConversationManager {"""),("""#ifdef FABLE_RETAIL_CSCRIPTCONVERSATIONMANAGER_REMOVECONVERSATION
""","""#ifdef FABLE_RETAIL_CSCRIPTCONVERSATIONMANAGER_ADDPERSONTOCONVERSATION
    // Opt-in (account C, row 0x00890710 CGameScriptInterface::AddPersonToConversation): Ego_r.pdb / FableWin.pdb
    // ?AddPersonToConversation@CScriptConversationManager@@QAEXJAAVCThing@@@Z, out of line at 0x006E5800. Declaration only.
    void AddPersonToConversation(long conversation, CThing& person);           // 0x006E5800
#endif
#ifdef FABLE_RETAIL_CSCRIPTCONVERSATIONMANAGER_REMOVECONVERSATION
"""))
