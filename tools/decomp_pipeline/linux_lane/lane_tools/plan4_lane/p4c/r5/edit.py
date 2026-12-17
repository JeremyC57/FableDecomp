#!/usr/bin/env python3
# r5 C3 kit P5C_C3_2: CTCAIScratchpad script-flag statics (Ego_d one-PDB names). Run from worktree root.
import re, sys, glob
C = 'rebuild/src/compiled'
MAP = {  # old token -> new member
 'g_playerUsingMeleeDummies':'PlayerUsingMeleeDummies','g_PlayerUsingMeleeDummies':'PlayerUsingMeleeDummies','g_dummyTypeInUse0':'PlayerUsingMeleeDummies',
 'g_PlayerUsingRangedDummies':'PlayerUsingRangedDummies','g_playerUsingRangedDummies':'PlayerUsingRangedDummies','g_dummyTypeInUse1':'PlayerUsingRangedDummies',
 'g_playerUsingWillDummies':'PlayerUsingWillDummies','g_PlayerUsingWillDummies':'PlayerUsingWillDummies','g_dummyTypeInUse2':'PlayerUsingWillDummies',
 'g_cheapHeadLooking':'CheapHeadLooking','g_CheapHeadLooking':'CheapHeadLooking','g_bQueryCreatureHeadPos':'CheapHeadLooking',
 'g_quitTavernGame':'QuitTavernGame','g_QuitTavernGame':'QuitTavernGame','g_bTavernGameQuitRequested':'QuitTavernGame','g_bTavernSkipYesNo':'QuitTavernGame',
 'g_prizeTavernTable':'PrizeTavernTable','g_PrizeTavernTable':'PrizeTavernTable','g_bTavernPrizesEnabled':'PrizeTavernTable',
 'g_spotTheAdditionBeaten':'SpotTheAdditionBeaten','g_SpotTheAdditionBeaten':'SpotTheAdditionBeaten','g_bTavernScoreReported':'SpotTheAdditionBeaten',
 'g_boastingEnabled':'BoastingEnabled',
}
ROWS = sys.argv[1].split(',')
TOK = re.compile(r'\b(' + '|'.join(MAP) + r')\b')
PRE = ('#define FABLE_RETAIL_DEF_CLASS_BASE\n'
       '#define FABLE_RETAIL_CTCAISCRATCHPAD_SCRIPT_FLAGS\n'
       '#include "engine/ETCInterfaceType.h"\n'
       '#include "engine/CTCAIScratchpad.h"   // CTCAIScratchpad script flags (Ego_d.pdb static members)\n')
for r in ROWS:
    fs = glob.glob(f'{C}/*/*/*_{r}.cpp'); assert len(fs) == 1, r; f = fs[0]
    src = open(f, encoding='latin-1').read().split('\n'); out = []; pre_done = False
    for ln in src:
        s = ln.lstrip()
        m = re.match(r'^\s*extern\s+(bool|unsigned char)\s+(\w+)\s*;(.*)$', ln)
        if m and m.group(2) in MAP:
            if not pre_done: out.append(PRE.rstrip('\n')); pre_done = True
            out.append(f'// {MAP[m.group(2)]}: was extern {m.group(1)} {m.group(2)};{m.group(3)}'.rstrip()); continue
        m = re.match(r'^(bool|unsigned char)\s+(\w+)\s*;(.*)$', ln)
        if m and m.group(2) in MAP:
            out.append(f'bool CTCAIScratchpad::{MAP[m.group(2)]};{m.group(3)}'); continue
        if s.startswith('//'): out.append(ln); continue
        code, sep, com = ln.partition('//')
        # uchar param stores keep the byte store (no bool normalisation): *(unsigned char*)&X = val;
        code = re.sub(r'\b(' + '|'.join(MAP) + r')\s*=\s*\(unsigned char\)\s*(\w+)\s*;', lambda mm: f'CTCAIScratchpad::{MAP[mm.group(1)]} = {mm.group(2)};', code)
        code = TOK.sub(lambda mm: f'CTCAIScratchpad::{MAP[mm.group(1)]}', code)
        out.append(code + sep + com)
    assert pre_done, ('no extern', r)
    open(f, 'w', encoding='latin-1').write('\n'.join(out)); print('EDITED', f)
