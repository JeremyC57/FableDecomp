import sys,re
v,o=sys.argv[1:]; t=open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_SCRIPTHANDLE_4/e/00f051d0.cpp',encoding='latin-1').read()
def cut(s):
    global t
    assert t.count(s)==1,s; t=t.replace(s,'')
cut('#define FABLE_RETAIL_CPREDICATEBASE_NOVTABLE\n'); cut('#pragma inline_depth(1)\n'); cut('#pragma inline_depth()\n')
t=re.sub(r'(?m)^inline (bool CScriptThing::IsAlive|const C3DVector& CScriptThing::GetPos|CScriptThing::CScriptThing\().*\n','',t)
t=t.replace('#define FABLE_RETAIL_NSCRIPT\n','#define FABLE_RETAIL_NSCRIPT\n#define FABLE_RETAIL_HAUNTED_THING_MEMBERS_PASS31\n',1)
if '~CIsThingAlive() { }' not in t: t=t.replace('inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }\n','inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }\ninline NScript::CIsThingAlive::~CIsThingAlive() { }\n')
if v in 'CD': t=t.replace('inline NScript::CIsThingAlive::CIsThingAlive(','inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) { }\ninline NScript::CIsThingAlive::CIsThingAlive(',1)
if v in 'BD': cut('#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR\n')
if v in 'GH':
    t=t.replace('#define FABLE_RETAIL_HAUNTED_THING_MEMBERS_PASS31\n','#define FABLE_RETAIL_CSCRIPTTHING_INLINE_DTOR\n#define FABLE_RETAIL_CSCRIPTTHING_INLINE_ISALIVE\n')
    t=t.replace('inline NScript::CIsThingAlive::CIsThingAlive(','inline const C3DVector& CScriptThing::GetPos() const { if (PImp.IsNull()) return NullCoord; return PImp->GetPos(); }\ninline NScript::CIsThingAlive::CIsThingAlive(',1)
    if v=='H': cut('#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR\n')
open(o,'w',encoding='latin-1').write(t)
