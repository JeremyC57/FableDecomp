# 00d408b0: the text kept in keep/ED6/d408_final.cpp, pragma lines guarded, notes brought up to date
import sys,os; sys.path.insert(0,'.')
from hd import new
t=open(os.environ['S']+'/keep/ED6/d408_final.cpp',encoding='latin1').read()
a='// Actual Thing, Game, Resource and BaseObject headers; named full-width PMFs for verified slots7/8.\n'; assert a in t; t=t.replace(a,'')
t=t.replace('''#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY
''','''// Inline-budget: inline_depth(1) round the constructor and the destructor of CIsThingConscious. Main calls CScriptThing's copy constructor 0x004ABE90 (0x00D408C7)
//   and ~CScriptThing 0x004AA840 (0x00D408E4) inside the expanded predicate, and copies the by-value argument of SetIsPushableByHero in place.
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY
''',1)
t=t.replace('#pragma inline_depth(1)\n','#ifdef _MSC_VER\n#pragma inline_depth(1)\n#endif\n').replace('#pragma inline_depth()\n','#ifdef _MSC_VER\n#pragma inline_depth()\n#endif\n')
new('w/06','00d408b0',t)
