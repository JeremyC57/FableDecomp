#!/usr/bin/env python3
"""gen_mm15.py <outdir>: HP15 item 3: the five CPlayerGui drawer forwards in HP14's 0x00437830 / 0x00437840 template (engine/CPlayerGui.h
+ the drawer's header, the self from CPlayerGui.h's HP13_DECLS / SCREENSHOTMESSAGE, the callee from the drawer's opt-in). Text only."""
import sys
out = sys.argv[1]
BASE = ['FABLE_RETAIL_CWIDESTRING', 'FABLE_RETAIL_CCHARSTRING', 'FABLE_RETAIL_CPLAYERGUI', 'FABLE_RETAIL_CPLAYERGUI_MEMBERS',
        'FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER', 'FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER_LAYOUT', 'FABLE_RETAIL_DEF_CLASS_BASE',
        'FABLE_RETAIL_CIVCOUNTEDPOINTER', 'FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE', 'FABLE_RETAIL_CENGINEPRIMITIVEHANDLE', 'FABLE_RETAIL_CTEXTURE',
        'FABLE_RETAIL_SCOPED_PTR']
R = [
 ('00437660', 'void CPlayerGui::DrawReceivedItems(const CEnginePrimitivePrepareInfo& info)', '?DrawReceivedItems@CPlayerGui@@QAEXABVCEnginePrimitivePrepareInfo@@@Z',
  'PDrawReceivedItems->Draw(info);', 'PDrawReceivedItems +0x198', '0x0064E978 ?Draw@CDrawReceivedItems@NPlayerGui@@QAEXABVCEnginePrimitivePrepareInfo@@@Z',
  ['FABLE_RETAIL_CPLAYERGUI_HP13_DECLS', 'FABLE_RETAIL_NPLAYERGUI_CDRAWRECEIVEDITEMS_PASS23'], 'engine/NPlayerGui_CDrawReceivedItems.h',
  'Forward_Draw_via0x198', 'the receiving-items drawer\'s Draw'),
 ('00437d00', 'void CPlayerGui::DrawBettingHUD(const CEnginePrimitivePrepareInfo& info)', '?DrawBettingHUD@CPlayerGui@@QAEXABVCEnginePrimitivePrepareInfo@@@Z',
  'PDrawBettingHUD->Draw(info);', 'PDrawBettingHUD +0x210', '0x00649952 ?Draw@CDrawBettingHUD@NPlayerGui@@QAEXABVCEnginePrimitivePrepareInfo@@@Z',
  ['FABLE_RETAIL_CPLAYERGUI_HP13_DECLS', 'FABLE_RETAIL_CDRAWBETTINGHUD_PASS30'], 'engine/NPlayerGui_CDrawBettingHUD.h',
  'Forward_Draw_via0x210', 'the betting HUD drawer\'s Draw'),
 ('004379b0', 'void CPlayerGui::OnEventAttack()', '?OnEventAttack@CPlayerGui@@QAEXXZ',
  'PDrawTargetInfo->OnEventAttack();', 'PDrawTargetInfo +0x1e8', '0x00644587 ?OnEventAttack@CDrawTargetInfo@NPlayerGui@@QAEXXZ',
  ['FABLE_RETAIL_CPLAYERGUI_HP13_DECLS', 'FABLE_RETAIL_TARGET_INFO_PASS30', 'FABLE_RETAIL_NPLAYERGUI_CDRAWTARGETINFO_HP15_DECLS'],
  'engine/NPlayerGui_CDrawTargetInfo.h', 'T::Run', 'the target-info drawer\'s OnEventAttack'),
 ('00437a10', 'void CPlayerGui::ToggleQuickAccessCharge(long button, bool charge)', '?ToggleQuickAccessCharge@CPlayerGui@@QAEXJ_N@Z',
  'PDrawQuickAccessIcons->ToggleCharge(button, charge);', 'PDrawQuickAccessIcons +0x1d8', '0x0064D92A ?ToggleCharge@CDrawQuickAccessIcons@NPlayerGui@@QAEXJ_N@Z',
  ['FABLE_RETAIL_CPLAYERGUI_HP13_DECLS', 'FABLE_RETAIL_NPLAYERGUI_CDRAWQUICKACCESSICONS_HP15_DECLS'],
  'engine/NPlayerGui_CDrawQuickAccessIcons.h', 'T::Run', 'the quick-access icons drawer\'s ToggleCharge'),
 ('00437a00', 'bool CPlayerGui::IsShowingScreenshotMessage()', '?IsShowingScreenshotMessage@CPlayerGui@@QAE_NXZ',
  'return PDrawNPCName->IsShowingScreenshotMessage();', 'PDrawNPCName +0x248', '0x00657240 ?IsShowingScreenshotMessage@CDrawNPCName@NPlayerGui@@QAE_NXZ',
  ['FABLE_RETAIL_CPLAYERGUI_SCREENSHOTMESSAGE', 'FABLE_RETAIL_NPLAYERGUI_CDRAWNPCNAME_HP15_DECLS'], 'engine/NPlayerGui_CDrawNPCName.h',
  'Forward_IsShowingScreenshotMessage_via0x248', 'the NPC-name drawer\'s IsShowingScreenshotMessage'),
]
for a, sig, self_, body, member, callee, defs, hdr, old, what in R:
    t = [f'// {sig.split(" ", 1)[1].split("(")[0]}() -- {what} (the forward through {member})'.replace('()() ', '() '),
         f'// Leaf: {self_}',
         f'// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}, 11 bytes (`mov ecx,[ecx+d] ; jmp`). Names: Ego_r.pdb / FableWin.pdb {self_}',
         f'//   (engine/CPlayerGui.h) and the callee {callee} ({hdr}).',
         f'// HP15 (2026-11-29, HP14 item 3 sub-shapes, RHP12-3): was the flat stand-in {old}; the class from engine/CPlayerGui.h (_MEMBERS: {member}).']
    t += [f'#define {d}' for d in BASE + defs]
    t += ['#include "fable_string.h"', '#include "stlport/fable_containers.h"', '#include "engine/CPlayerGui.h"', f'#include "{hdr}"', '',
          sig, '{', '    ' + body, '}', '']
    open(f'{out}/{a}.cpp', 'w').write('\n'.join(t)); print(a)
