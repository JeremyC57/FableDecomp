#!/usr/bin/env python3
"""port_lcbip.py <file.cpp>: HP12 item 1, the local_cbaseintelligentpointer shape (0x008D04E0 only: a single-row shape, scripted so
the edit is reproducible), applied after port_cgst12.py. The row's local `struct CBaseIntelligentPointer` (vptr, Info, GetPItem,
in-class GetPTypedItem helper) is replaced at its own position by engine/CIntelligentPointer.h's retail branch (the generator's
prerequisite include then repeats it, guarded), and the helper becomes a free inline over `const CBaseIntelligentPointer&` (the
HP11 HOLDS route). The one call is respelled `GetPTypedItem(message->POriginator)`."""
import sys, re
f = sys.argv[1]; t = open(f).read()
pat = r'struct CBaseIntelligentPointer \{\n    void\* __vftable;\n    void\* Info;\n    CBaseObject\* GetPItem\(\) const;[^\n]*\n    CThingRetail\* GetPTypedItem\(\) const\n    \{\n        return (\(GetPItem\(\)[^\n]*);\n    \}\n\};\n'
m = re.search(pat, t)
if not m: print(f, 'NO_MATCH'); sys.exit(1)
body = m.group(1).replace('GetPItem()', 'p.GetPItem()')
new = ('// HP12: the local CBaseIntelligentPointer model -> engine/CIntelligentPointer.h (retail branch: vptr +0, PData +4; GetPItem 0x00A01B50);\n'
       '//   its in-class GetPTypedItem helper is a free inline over the shared class (HP11 HOLDS route).\n'
       '#define FABLE_RETAIL_CINTELLIGENTPOINTER\n#include "engine/CIntelligentPointer.h"\n'
       'inline CThingRetail* GetPTypedItem(const CBaseIntelligentPointer& p)\n{\n    return ' + body + ';\n}\n')
t = t[:m.start()] + new + t[m.end():]
t, k = re.subn(r'message->POriginator\.GetPTypedItem\(\)', 'GetPTypedItem(message->POriginator)', t)
open(f, 'w').write(t); print(f, 'ok', k)
