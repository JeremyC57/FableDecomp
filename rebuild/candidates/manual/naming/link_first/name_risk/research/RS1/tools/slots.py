"""slots.py: the right virtual functions of the base classes that rows model by themselves, in slot order, taken from the shared headers.
Writes blocks/<Class>Slots.h: the declarations of a range of slots, to be included inside a class body."""
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from base import *; import cxx
def header_slots(cls):
    s = open(f'{INC}/engine/{cls}.h', encoding='utf-8').read(); out = {}
    for m in re.finditer(r'^\s*(?:protected:\s*)?virtual ([^;{]*?);\s*(?:public:\s*)?//\s*(\d+) 0x([0-9A-Fa-f]{8})', s, re.M | re.S):
        out[int(m.group(2))] = ('virtual ' + re.sub(r'\s+', ' ', m.group(1)) + ';', m.group(3).lower())
    # an opt-in body in the header: the plain declaration stands in its #else branch, which the pattern above reads
    return out
ORDER = {'CScriptThing': list(range(1, 79)), 'CScriptGameResourceObjectScriptedThingBase': list(range(1, 13)) + [14, 13] + list(range(15, 30))}
PROT = {'CScriptThing': {78}, 'CScriptGameResourceObjectScriptedThingBase': {1}}
def write(cls):
    H = header_slots(cls); assert sorted(H) == sorted(ORDER[cls]), (cls, sorted(set(ORDER[cls]) ^ set(H)))
    L = [f'// engine/{cls}Slots.h: the virtual functions of {cls} in slot order, for a row that must keep a class model of its own',
         f'// (retail expands other copies of the constructor or destructor there). Same declarations as engine/{cls}.h; a row states no slot itself.',
         '// Use: inside the class body, after `public:`; no include guard, it is included once per range:',
         '//     #define FABLE_SLOT_FIRST 7', '//     #define FABLE_SLOT_LAST 20', f'//     #include "engine/{cls}Slots.h"',
         '// Before the class: #include "engine/fable_slot_types.h".']
    for n in ORDER[cls]:
        d, a = H[n]; d = d.replace('FableNScriptUInt64', 'unsigned __int64'); p = ('protected: ', ' public:') if n in PROT[cls] else ('', '')
        L += [f'#if FABLE_SLOT_FIRST <= {n} && {n} <= FABLE_SLOT_LAST', f'    {p[0]}{d}{p[1]}  // slot {n}  0x{a.upper()}', '#endif']
    L += ['#undef FABLE_SLOT_FIRST', '#undef FABLE_SLOT_LAST', '']
    open(f'{ME}/blocks/{cls}Slots.h', 'w').write('\n'.join(L)); return H
if __name__ == '__main__':
    for c in ORDER: H = write(c); print(c, len(H))
