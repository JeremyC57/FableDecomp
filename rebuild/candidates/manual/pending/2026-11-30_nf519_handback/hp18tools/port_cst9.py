#!/usr/bin/env python3
"""port_cst9.py <src.cpp> <out.cpp> <dtor: force|inline>: HP9 item 3 (RHP8-5). Port a row's local CScriptThing model (the
CCPPointerInfo + CCountedPointerScriptThing + `class CScriptThing : public CBaseClass {...};` block of the landed WatchForPickpocketing
form) onto engine/CScriptThing.h (FABLE_RETAIL_NSCRIPT) + engine/CCountedPointer.h, in HP7's 0x00D16570 form: the members the row's
leaf expands are defined inline after the header include (the default ctor when the model had one, ~CScriptThing with the model's
inline keyword, the in-class wrapper bodies respelled `PImp.Data->X(` -> `PImp->X(` as in the EQ copies, operator== on IsEqualTo).
The rest of the row is unchanged. Writes only <out.cpp>."""
import sys, re
src, out, dt = sys.argv[1:4]; t = open(src, encoding='utf-8').read()
a = t.index('class CCPPointerInfo'); b0 = t.index('class CScriptThing : public CBaseClass'); b = t.index('\n};', b0) + 3
model = t[b0:b]
inc = '#include "engine/CBaseClass.h"'
pre = t[:a]; mid = t[a:b0]
assert inc in mid
lines = [inc + '                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0',
         '#include "engine/CCountedPointer.h"',
         '// CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc); HP9 port of the',
         '// local model (RHP8-5). Retail expands these at this row\'s sites (the local model had them in class): defined inline after the header.',
         '#define FABLE_RETAIL_NSCRIPT', '#include "engine/CScriptThing.h"']
if re.search(r'^\s*CScriptThing\(\)\s*\{\s*\}', model, re.M): lines.append('inline CScriptThing::CScriptThing() {}')
lines.append(('FABLE_FORCEINLINE' if dt == 'force' else 'inline') + ' CScriptThing::~CScriptThing() {}')
for m in re.finditer(r'virtual bool (Msg\w+)\(const CCharString& (\w+)\) const\s*//[^\n]*\n\s*\{\s*if \(!PImp\.Data\)\s*return false;\s*return PImp\.Data->\1\(\2\);\s*\}', model):
    lines.append(f'inline bool CScriptThing::{m.group(1)}(const CCharString& {m.group(2)}) const {{ if (!PImp.Data) return false; return PImp->{m.group(1)}({m.group(2)}); }}')
if 'operator==' in model:
    lines.append('inline bool CScriptThing::operator==(const CScriptThing& other) const { return PImp->IsEqualTo(*other.PImp.Data); }')
open(out, 'w', encoding='utf-8').write(pre + '\n'.join(lines) + t[b:])
print(out, len(lines))
