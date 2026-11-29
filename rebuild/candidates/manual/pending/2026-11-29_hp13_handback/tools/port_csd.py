#!/usr/bin/env python3
"""port_csd.py <src> <out>: HP13 item 1 family port: the row-local `class CCombatSequenceDef : public CDefClassBase { ... };` model is
replaced by `#define FABLE_RETAIL_CCOMBATSEQUENCEDEF` + `#include "engine/CCombatSequenceDef.h"` at the same place (the includer already
defines FABLE_RETAIL_DEF_CLASS_BASE); a 'no shared header' comment on CCombatSequenceDef is updated. Exits 1 when the block is not found."""
import sys, re
t = open(sys.argv[1], encoding='utf-8').read()
m = re.search(r'^class CCombatSequenceDef : public CDefClassBase \{[^\n]*\n(?:.*\n)*?\};\n', t, re.M)
if not m: print('NO_BLOCK', sys.argv[1]); sys.exit(1)
rep = ('#define FABLE_RETAIL_CCOMBATSEQUENCEDEF                       // HP13 (RHP12-2): the class from its generated header (Ego_r.pdb layout at retail offsets)\n'
       '#include "engine/CCombatSequenceDef.h"\n')
t = t[:m.start()] + rep + t[m.end():]
t = t.replace('CCombatSequenceBase and CCombatSequenceDef have no shared header (both are quarantined;',
              'CCombatSequenceBase is modelled locally (HP13: CCombatSequenceDef now from engine/CCombatSequenceDef.h;')
t = t.replace('CCombatSequenceDef with the three module types only.', 'formerly CCombatSequenceDef with the three module types only.')
open(sys.argv[2], 'w', encoding='utf-8').write(t); print('OK', sys.argv[2])
