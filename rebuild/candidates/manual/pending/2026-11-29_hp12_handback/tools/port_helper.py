#!/usr/bin/env python3
"""port_helper.py <in.cpp> <out.cpp>: HP12 item 1, the standin_with_inline_helper shape (0x008D0730 only: a single-row shape, scripted
so the edit is reproducible), run BEFORE port_cgst12.py. The stand-in's in-class helper
`CThingRetail* GetThing() const { return (CThingRetail*)((const CBaseIntelligentPointer*)PThing)->GetPItem(); }` becomes a free inline
over `const CGameScriptThing*` (HP11 HOLDS route) placed right after the stand-in (so after the generator's include), and the calls `GetThing()` become `GetThing(this)`, so
the stand-in is member-less and the generator replaces it."""
import sys, re
src, out = sys.argv[1:3]; t = open(src).read()
helper = '    CThingRetail* GetThing() const { return (CThingRetail*)((const CBaseIntelligentPointer*)PThing)->GetPItem(); }\n'
sm = re.search(r'struct CGameScriptThingMethods : CGameScriptThing \{\n', t)
assert sm and t.count(helper) == 1
free = ('// HP12: the stand-in\'s in-class GetThing helper as a free inline over the PDB class (HP11 HOLDS route); PThing is the\n'
        '//   retail CIntelligentPointer<CThing> member (+0x0c).\n'
        'inline CThingRetail* GetThing(const CGameScriptThing* self) { return (CThingRetail*)((const CBaseIntelligentPointer*)&self->PThing)->GetPItem(); }\n')
t = t.replace(helper, '')
body = t[t.index('::IsBeingCarriedBy(const CCharString& name) const\n{'):]
head = t[:len(t) - len(body)]
body, k = re.subn(r'\bGetThing\(\)', 'GetThing(this)', body)
t = head + body
t = t.replace('struct CGameScriptThingMethods : CGameScriptThing {\n    bool IsBeingCarriedBy(const CCharString& name) const;\n};',
              'struct CGameScriptThingMethods : CGameScriptThing { bool IsBeingCarriedBy(const CCharString& name) const; };\n' + free.rstrip('\n'))
open(out, 'w').write(t); print(out, 'calls', k)
