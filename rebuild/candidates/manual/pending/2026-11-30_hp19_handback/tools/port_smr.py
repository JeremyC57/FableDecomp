#!/usr/bin/env python3
"""port_smr.py <file.cpp>...: HP14 item 1, the flat_cscriptthing + scriptmethods_return shape (0x008D1B80 / 0x008D1DD0 / 0x008D21B0),
applied after port_cgst12.py. The R489-3 class-type return retype (brief item 1; HP11 HOLDS route), with the NSCRIPT port:
  - the flat engine/CScriptThing.h include becomes the NSCRIPT branch (CCountedPointer first, the header's contract);
  - the stand-in `ScriptMethods` (a CScriptThing model: CBaseClassNative base, CountedScriptImp pimpl, the 78-slot list) and its
    asserts are dropped; the self returns the PDB CScriptThing by value (?...@CGameScriptThing@@UBE?AVCScriptThing@@XZ);
  - GameScriptThingManager::GetNullScriptThing -> CGameScriptThingManager::GetNullScriptThing (0x00704730, its landed self, as the
    accepted 0x008D0610 binds it); CThingNative::GetScriptThing keeps its stand-in scope and returns CScriptThing (a local
    `class CThing` would flip strict PASS -> HEADER_POLICY, r449d: CThing has engine/CThing.h).
Edits in place; prints one line per file with the edit counts."""
import sys, re
for f in sys.argv[1:]:
    t = open(f).read(); c = []
    def sub(p, r, n=1, fl=0):
        global t
        t, k = re.subn(p, r, t, count=n, flags=fl); c.append(k)
    sub(r'^#include "engine/CScriptThing.h"\n', '#include "engine/CCountedPointer.h"\n#define FABLE_RETAIL_NSCRIPT\n#include "engine/CScriptThing.h"\n', fl=re.M)
    sub(r'^struct ScriptMethods;\n', '', fl=re.M)
    sub(r' ScriptMethods GetScriptThing\(\)const;\}; //004C7E50 const per PDB004C9A10\n',
        ' CScriptThing GetScriptThing()const;}; //004C7E50 const per PDB004C9A10 (HP12: returns the PDB CScriptThing; the stand-in scope stays:\n'
        '//   a local `class CThing` declaration turns strict PASS -> HEADER_POLICY here, r449d)\n')
    sub(r'^struct CBaseClassNative\{[^\n]*\n', '', fl=re.M)
    sub(r'^struct CountedScriptImp\{[^\n]*\n', '', fl=re.M)
    sub(r'^struct ScriptMethods:CBaseClassNative\{\n.*?\n\};\n', '', fl=re.M | re.S)
    sub(r'^FABLE_STATIC_ASSERT\([^\n]*ScriptMethods[^\n]*\n', '', n=3, fl=re.M)
    sub(r'^struct GameScriptThingManager\{ScriptMethods GetNullScriptThing\(\);\};',
        'class CGameScriptThingManager { public: CScriptThing GetNullScriptThing(); };', fl=re.M)
    sub(r'GameScriptThingManager\* ScriptThings;', 'CGameScriptThingManager* ScriptThings;')
    sub(r'^ScriptMethods CGameScriptThing::', 'CScriptThing CGameScriptThing::', fl=re.M)
    left = len(re.findall(r'\bScriptMethods\b', t))
    open(f, 'w').write(t); print(f, ' '.join(map(str, c)), 'ScriptMethods_left', left)
