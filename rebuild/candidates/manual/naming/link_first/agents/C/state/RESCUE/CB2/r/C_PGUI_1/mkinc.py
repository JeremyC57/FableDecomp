# headers of the kit, anew from the head of wt_cb2_h; every change stands under one switch, so no other reader's text changes
import subprocess
S='/tmp/claude-0/s/912842151751/scratchpad'; H=S+'/wt_cb2_h'; I=S+'/lanes/CB2/r/C_PGUI_1/inc/engine/'
U='FABLE_RETAIL_PLAYER_GUI_UNIT'
def ed(f,L):
    t=subprocess.run(['git','-C',H,'show','HEAD:rebuild/include/engine/'+f],capture_output=True,text=True,check=True).stdout
    for a,b in L: assert t.count(a)==1,(f,a[:80],t.count(a)); t=t.replace(a,b)
    open(I+f,'w').write(t)
def after(a,b): return (a,a+b)
def decl(line,note='kit C_PGUI_1, row 0x0043A080: public in Ego_r.pdb and FableWin.pdb; declaration only'): return '#ifdef %s   // %s\n%s\n#endif\n'%(U,note,line)
E='enum EPlayerGuiMode { };                                             // W4EPlayerGuiMode@@ (enumerators not needed here)\n'
ed('CPlayerGui.h',[
('''#include "engine/NHeroInformationScreens_CManager.h"
''','''#include "engine/NHeroInformationScreens_CManager.h"
#ifdef FABLE_RETAIL_PLAYER_GUI_UNIT
#include "engine/CInterpolationInfo.h"                           // parameter type of UpdateTimer and RenderUpdateGuiTimers (nested class)
#endif
'''),
('class CScriptScreenText; class CScreenMessage;\n}\n'+E,'class CScriptScreenText; class CScreenMessage;\n}\n#ifdef FABLE_RETAIL_PLAYER_GUI_UNIT\nenum EPlayerGuiMode { PLAYER_GUI_OPEN, PLAYER_GUI_CLOSED, PLAYER_GUI_OPENING, PLAYER_GUI_CLOSING };   // Ego_r.pdb and FableWin.pdb\n#else\n'+E+'#endif\n'),
('''    EPlayerGuiMode GuiMode;                                              // +0x294
    float FadeInTimer;                                                   // +0x298
''','''#ifdef FABLE_RETAIL_PLAYER_GUI_UNIT
    // mutable is a conclusion, no PDB records it: RenderUpdateGuiTimers and UpdateTimer are const in both PDBs, and the first passes these two members
    // to the second by non-const reference (Fable.exe 0x004387FD..0x00438818).
    mutable EPlayerGuiMode GuiMode;                                      // +0x294
    mutable float FadeInTimer;                                           // +0x298
#else
    EPlayerGuiMode GuiMode;                                              // +0x294
    float FadeInTimer;                                                   // +0x298
#endif
'''),
('''#ifdef FABLE_RETAIL_CPLAYERGUI_DRAWPREPAREPRIMITIVES
    // Retail opt-in (wfA2''','''#ifdef FABLE_RETAIL_PLAYER_GUI_UNIT
    // Opt-in (account C, 2026-12-27, kit C_PGUI_1; needs FABLE_RETAIL_CPLAYERGUI_MEMBERS): the functions of player_gui.obj that stand in the file of
    // PeekGuiDef (0x00438570) and those they call, spelling, const and access as in Ego_r.pdb and FableWin.pdb. Declarations only.
    void ClearGui();                                                     // 0x00438230
    void InitialActivate();                                              // 0x0043A380
    void AddScreenMessage(const CWideString& text);                      // 0x00438AA0
private:
    void UpdateRenown();                                                 // 0x00439E00
    void UpdateMorality();                                               // 0x00439F20
    void UpdateCrime();                                                  // 0x004385F0
    void UpdateTimer(const CInterpolationInfo::CInterpolationInfoSet& set, float opening_time, float closing_time,
                     EPlayerGuiMode& mode, float& timer) const;          // 0x00437500
#ifndef FABLE_RETAIL_CPLAYERGUI_DRAWPREPAREPRIMITIVES
    void RenderUpdateGuiTimers(const CInterpolationInfo::CInterpolationInfoSet& set) const;   // 0x004387F0
#endif
public:
#endif
#ifdef FABLE_RETAIL_CPLAYERGUI_DRAWPREPAREPRIMITIVES
    // Retail opt-in (wfA2'''),
])
ed('NPlayerGui_CDrawQuestInfo.h',[
('#ifdef FABLE_RETAIL_CDRAWQUESTINFO_HP28_GUIMODE\n','''#ifdef FABLE_RETAIL_PLAYER_GUI_UNIT
    // Opt-in (account C, 2026-12-27, kit C_PGUI_1): both functions, and the data GuiMode .. OraclePrimitiveHandles, are public in the class records of
    // Ego_r.pdb and FableWin.pdb; Name, Text and Elements are private there.
public:
    void Clear();                                                        // 0x00647319
    void Update();                                                       // 0x0064A32E
#endif
#ifdef FABLE_RETAIL_CDRAWQUESTINFO_HP28_GUIMODE
'''),
('    std::vector<CEnginePrimitiveHandle> OraclePrimitiveHandles;\n    CWideString Name,Text;\n','    std::vector<CEnginePrimitiveHandle> OraclePrimitiveHandles;\n#ifdef FABLE_RETAIL_PLAYER_GUI_UNIT\nprivate:\n#endif\n    CWideString Name,Text;\n'),
])
import re
D=S+'/lanes/CB2/r/C_PGUI_T/inc/engine/'
for f,ln in (('CSubtitleRenderer.h','void Update(bool paused);'),('NHeroInformationScreens_CManager.h','void Update();'),('NPlayerGui_CDrawGuildSeal.h','void Update();'),('NPlayerGui_CDrawMeleeActionButtonEffects.h','void Update();'),('NPlayerGui_CDrawPerceivers.h','void Update();'),('NPlayerGui_CDrawQuickAccessIcons.h','void Update();')):
    d=open(D+f).read().split('\n'); i=[k for k,l in enumerate(d) if l.strip().startswith(ln)]; assert len(i)==1,(f,i); i=i[0]
    ctx='\n'.join(d[i-2:i])+'\n'; ed(f,[after(ctx,decl(d[i]))])
