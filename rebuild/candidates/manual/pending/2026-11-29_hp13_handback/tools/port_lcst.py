#!/usr/bin/env python3
"""port_lcst.py <file.cpp>...: HP13 item 1, the local_cscriptthing shape (0x008D0C50 / 0x008D0E00), applied after port_cgst12.py.
The row's local polymorphic `class CScriptThing` (vtable 0x01238C8C model, in-class GetName body) and its `struct CScriptThingImp`
pimpl view are dropped for engine/CScriptThing.h's NSCRIPT branch (the generator already put it before engine/CGameScriptThing.h).
The in-class GetName body the leaf expands goes out of class after the include, as `inline`, in the landed 0x004AA8B0 text
(the header's own contract comment: "a row that needs an inline body defines it out of class after the include").
Edits the file in place; prints one line per file."""
import sys, re
BODY = ('// HP12: CScriptThing::GetName (slot 1, 0x004AA8B0) inline here: the leaf expands it (devirtualised on the named local);\n'
        '//   the landed 0x004AA8B0 text, after engine/CScriptThing.h (its contract comment).\n'
        'inline const CCharString& CScriptThing::GetName() const\n{\n    const CScriptThing* imp = PImp.Data;\n'
        '    if (imp == 0)\n        return NullString;\n    return imp->GetName();\n}\n')
for f in sys.argv[1:]:
    t = open(f).read(); n = 0
    for pat in (r'\nstruct CScriptThingImp \{.*?\n\};[^\n]*\n', r'\nclass CScriptThing \{ public:.*?\n\};[^\n]*\n'):
        t, k = re.subn(pat, '\n', t, count=1, flags=re.S); n += k
    m = re.search(r'#include "engine/CGameScriptThing.h"\n', t)
    if n != 2 or not m: print(f, 'NO_MATCH', n); continue
    t = t[:m.end()] + BODY + t[m.end():]
    open(f, 'w').write(t); print(f, 'ok')
