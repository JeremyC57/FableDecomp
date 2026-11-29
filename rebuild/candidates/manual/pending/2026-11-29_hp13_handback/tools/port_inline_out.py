#!/usr/bin/env python3
"""port_inline_out.py <workdir>: HP13 item 1, second shape for 0x008D0730 / 0x008D04E0 (after port_helper.py + port_cgst12.py, and
port_cgst12.py + port_lcbip.py): the free inline helpers emitted renamed non-PDB pick-any copies (R499-3b), so each helper is written
out at its uses. Edits <workdir>/g1/008d0730.cpp and <workdir>/g1/008d04e0.cpp in place (run from <workdir>)."""
import re, os, sys
os.chdir(sys.argv[1])
f='g1/008d0730.cpp'; t=open(f).read()
old=[l for l in t.split('\n') if l.startswith('inline CThingRetail* GetThing(')][0]
t=t.replace(old+'\n','')
t=t.replace("// HP12: the stand-in's in-class GetThing helper as a free inline over the PDB class (HP11 HOLDS route); PThing is the\n//   retail CIntelligentPointer<CThing> member (+0x0c).\n",
 "// HP12: the stand-in's in-class GetThing helper is written out at its three uses (`(CThingRetail*)PThing.GetPItem()`, PThing the\n//   retail CIntelligentPointer<CThing> member +0x0c): a free inline helper emits a renamed non-PDB pick-any copy (R499-3b).\n")
t,k=re.subn(r'GetThing\(this\)','((CThingRetail*)PThing.GetPItem())',t); print(f,k)
open(f,'w').write(t)
f='g1/008d04e0.cpp'; t=open(f).read()
m=re.search(r'inline CThingRetail\* GetPTypedItem\(const CBaseIntelligentPointer& p\)\n\{\n    return (.*?);\n\}\n',t,re.S)
expr=m.group(1).replace('p.GetPItem()','message->POriginator.GetPItem()')
t=t[:m.start()]+t[m.end():]
t=t.replace("//   its in-class GetPTypedItem helper is a free inline over the shared class (HP11 HOLDS route).\n",
 "//   its in-class GetPTypedItem helper is written out at its one use (a free inline helper emits a renamed non-PDB pick-any copy, R499-3b).\n")
t,k=re.subn(r'GetPTypedItem\(message->POriginator\)','('+expr.replace('\\','\\\\')+')',t); print(f,k)
open(f,'w').write(t)
