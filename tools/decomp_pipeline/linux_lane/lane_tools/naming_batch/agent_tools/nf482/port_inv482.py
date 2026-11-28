#!/usr/bin/env python3
"""port_inv482.py <batch> <addr...>: NF482 class-port generator for callers of NInventory::CTCInventoryBase (route B).
For each row: the HEAD source's local model of the base (`struct|class CTCInventoryBase ... };`, global scope, a stand-in of the real
namespaced class) is replaced by the shared header engine/NInventory_CTCInventoryBase.h under its landed _VTABLE opt-in (87 landed
definers; slot-ordered virtuals, sizeof 0x130 asserted), with the define set of the landed sibling 0x004E7D62; the derived local
model keeps its own members, but derives from NInventory::CTCInventoryBase, drops the members the base already provides (a leading
`__vftable`, pads, `InventorySelectionState` at +0x1C) and pads from 0x130 to its first own member; qualified calls
`CTCInventoryBase::X(` become `NInventory::CTCInventoryBase::X(`. Each override the base declares virtual becomes virtual
(QAE -> UAE: the Ego_r / FableWin spelling of the self). The rows' own text otherwise stays byte for byte; a provenance comment is
added. Spec per row: SPEC[addr] = (derived class name, first own member offset, [derived member lines to drop][, [extra existing opt-ins]]).
Writes batches/<b>/rows/<a>.cpp and batches/<b>/orig/rows/<a>.cpp (HEAD copy); prints the diff stat."""
import sys, os, re, shutil, difflib
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import nf
SPEC = {
    '00581a3b': ('CTCInventory', 0x1cc, []),
    '00581a54': ('CTCInventory', 0x1cc, []),
    '00581b01': ('CTCInventory', 0x1cc, []),
    '0056e5ec': ('CTCInventoryExperience', 0x1c8, [r'void\* __vftable;', r'unsigned char _pad_04\[0x18\];', r'long InventorySelectionState;', r'unsigned char _pad_20\[0x1A8\];']),
    '0056e60f': ('CTCInventoryExperience', 0x1c8, [r'void\* __vftable;', r'unsigned char _pad_04\[0x18\];', r'long InventorySelectionState;', r'unsigned char _pad_20\[0x1A8\];']),
    '005f6b47': ('CTCInventoryAbilities', 0x144, [], ['FABLE_RETAIL_CTCINVENTORYBASE_ONINITIALACTIVATE']),
}
PRE = '''// NF482 class port (2026-11-28): the base is the shared NInventory::CTCInventoryBase (engine/NInventory_CTCInventoryBase.h: retail
// layout, sizeof 0x130 asserted; its _VTABLE opt-in declares the class's virtuals in retail slot order, Ego_r / FableWin spellings),
// replacing this row's global-scope stand-in model; the qualified base call now binds the PDB spelling, and the override is virtual
// (the Ego_r / FableWin U spelling of the self). %s stays the row's local retail-offset model, from +0x130.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CTHING
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/NInventory_CTCInventoryBase.h"
'''
b = sys.argv[1]; B = os.path.join(str(nf.A), 'batches', b)
for d in ('rows', 'orig/rows', 'orig/tests'): os.makedirs(os.path.join(B, d), exist_ok=True)
for a in sys.argv[2:]:
    cls, first, drops = SPEC[a][:3]; extra = SPEC[a][3] if len(SPEC[a]) > 3 else []
    src = open(nf.src_of(a), encoding='utf-8').read()
    m = re.search(r'^(struct|class) CTCInventoryBase \{.*?^\};\n\n?', src, re.S | re.M)
    assert m, a
    pre = (PRE % cls).replace('#define FABLE_RETAIL_CTHING\n', '#define FABLE_RETAIL_CTHING\n' + ''.join('#define %s   // existing landed opt-in (the callee\'s virtual declaration)\n' % e for e in extra))
    s = src[:m.start()] + pre + '\n' + src[m.end():]
    hm = re.search(r'^class %s : public CTCInventoryBase \{ public:\n' % cls, s, re.M)
    assert hm, a
    body_start = hm.end()
    s = s[:hm.start()] + 'class %s : public NInventory::CTCInventoryBase { public:\n' % cls + '    unsigned char _pad_0x130[0x%x - 0x130];\n' % first + s[body_start:]
    for d in drops:
        s2 = re.sub(r'^[ \t]*' + d + r'[^\n]*\n', '', s, count=1, flags=re.M); assert s2 != s, (a, d); s = s2
    s2 = re.sub(r'(?<![\w:])CTCInventoryBase::(\w+)\(', r'NInventory::CTCInventoryBase::\1(', s); assert s2 != s, a; s = s2
    open(os.path.join(B, 'rows', a + '.cpp'), 'w', encoding='utf-8').write(s)
    shutil.copy(nf.src_of(a), os.path.join(B, 'orig/rows', a + '.cpp'))
    t = nf.test_of(a)
    if t and t.exists(): shutil.copy(t, os.path.join(B, 'orig/tests', a + '_test.cpp'))
    dl = list(difflib.unified_diff(src.splitlines(), s.splitlines(), lineterm='', n=0))
    print(a, cls, '+%d -%d' % (sum(1 for l in dl if l.startswith('+') and not l.startswith('+++')), sum(1 for l in dl if l.startswith('-') and not l.startswith('---'))))
