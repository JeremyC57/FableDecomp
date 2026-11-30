#!/usr/bin/env python3
"""port_dsu.py <outdir>: HP17 item 3 (RHP16-2): three CDrawStatUpdates rows ported from their row-local models to the new
engine/NPlayerGui_CDrawStatUpdates.h (FABLE_RETAIL_NPLAYERGUI_CDRAWSTATUPDATES). Reads the landed sources, writes <outdir>/<addr>.cpp."""
import sys
R = '/home/user/FableDecomp/rebuild/src/compiled/'; out = sys.argv[1]
DEF = '#define FABLE_RETAIL_NPLAYERGUI_CDRAWSTATUPDATES               // HP17 (RHP16-2): the class from its shared header\n#include "engine/NPlayerGui_CDrawStatUpdates.h"\n'
def sub(t, a, b, n=1):
    assert t.count(a) == n, (a[:60], t.count(a)); return t.replace(a, b)
# 0x00437930 CPlayerGui::AddMoralityChange
t = open(R + '00/43/CPlayerGui_AddMoralityChange_00437930.cpp', encoding='utf-8').read()
t = sub(t, '''#include "engine/NPlayerGui_CDrawBase.h"

namespace NPlayerGui {
class CDrawStatUpdates : public CDrawBase {
public:
    long LastRenownChange;                  // +0x28
    long LastMoralityChange;                // +0x2c
};
}
''', DEF)
t = sub(t, '    PDrawStatUpdates->LastMoralityChange = change;\n', '    PDrawStatUpdates->SetMoralityChange(change);\n')
t = sub(t, '//   LastMoralityChange is +0x2c, as the landed ctor 0x0064E0A1 models it. No shared header for the class: a row-local model (RHP2-2; the\n//   fields the row writes only, public here as the out-of-line CPlayerGui member reaches them).\n',
        '//   LastMoralityChange is +0x2c, as the landed ctor 0x0064E0A1 stores it. HP17: the class from engine/NPlayerGui_CDrawStatUpdates.h;\n//   the store is FableWin.pdb\'s inline ?SetMoralityChange@CDrawStatUpdates@NPlayerGui@@QAEXJ@Z.\n')
open(out + '/00437930.cpp', 'w', encoding='utf-8').write(t)
# 0x0043A080 CPlayerGui::Update
t = open(R + '00/43/CPlayerGui_Update_0043a080.cpp', encoding='utf-8').read()
t = sub(t, 'class CDrawStatUpdates { public: void Update(); };                 // 0x0064A060\n', '')
t = sub(t, 'namespace NHeroInformationScreens { class CManager { public: void Update(); }; }   // 0x0066E8EE\n',
        'namespace NHeroInformationScreens { class CManager { public: void Update(); }; }   // 0x0066E8EE\n' + DEF)
open(out + '/0043a080.cpp', 'w', encoding='utf-8').write(t)
# 0x0064E0A1 CDrawStatUpdates::CDrawStatUpdates
t = open(R + '00/64/NPlayerGuiCDrawStatUpdates_CDrawStatUpdates_0064e0a1.cpp', encoding='utf-8').read()
i = t.index('class CPlayerGui;\n'); j = t.index('\nCDrawStatUpdates::CDrawStatUpdates(CPlayerGui& gui') + 1
head = t[:i]; body = t[j:]
head = head.replace('// Layout (Ego_r.pdb names, retail offsets 4 lower): LastRenownChange +0x28, LastMoralityChange +0x2c, Initialised +0x30,\n//   PreviousStats (vector<long>, STLport 0xC) +0x34.\n',
 '// Layout: engine/NPlayerGui_CDrawStatUpdates.h (HP17, RHP16-2: Ego_r.pdb order and types on the retail-sized CDrawBase): LastRenownChange\n'
 '//   +0x28, LastMoralityChange +0x2c, Initialised +0x30, PreviousStats (vector<long>, STLport 0xC) +0x34. CDrawBase opt-ins: the\n'
 '//   out-of-line ctor (CTOR), retail slot order (VSLOTS: slot 1 is ?ClearPrimitives@CDrawBase@NPlayerGui@@UAEXXZ 0x00442760) and no\n'
 '//   declared destructor (IMPLICIT_DTOR); resize(n) declared only (STLP_VECTOR_RESIZE_ONE_DECL, called out of line).\n')
mid = ('#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_CTOR\n#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_VSLOTS\n#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR\n'
       '#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL\n' + DEF + '\nnamespace NPlayerGui {\n\n')
open(out + '/0064e0a1.cpp', 'w', encoding='utf-8').write(head + mid + body)
print('OK')
