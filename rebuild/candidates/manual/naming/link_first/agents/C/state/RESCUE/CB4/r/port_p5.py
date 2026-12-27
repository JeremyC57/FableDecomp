import sys; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/tools')
from portlib import *
p=P('R2P5.orig','C_R2PLAIN_5'); D='#define FABLE_RETAIL_'
p('00cb97b0',('NScript::CRuntimeScriptedEntityPersist::NScript::CRuntimeScriptedEntityPersist::','NScript::CRuntimeScriptedEntityPersist::') if 0 else ('class CCharString { public: void* PStringData; };\n',''),
 ('namespace NScript { class CRuntimeScriptedEntityPersist { public: class CPersistInfo; }; }\n',D+'CCHARSTRING\n#include "engine/CRuntimeScriptedEntityPersist.h"\n'),
 cuts=[('class NScript::CRuntimeScriptedEntityPersist::CPersistInfo {','')])
for r in ('00cef950','00cfad30'):
    p(r,cuts=[('class CScriptBase {',''),('template <class TData>\nstruct CLevelScriptBase',('' if r=='00cef950' else D+'NSCRIPT\n')+D+'CLEVELSCRIPTBASE\n#include "engine/CLevelScriptBase.h"\n')])
p('00cfad30',('template <class T> class _Vector_base {','template <class T, class A = allocator<T> > class _Vector_base {'),('template <class T> class vector : public _Vector_base<T> {','template <class T, class A = allocator<T> > class vector : public _Vector_base<T, A> {'),('    vector() : _Vector_base<T>(','    vector() : _Vector_base<T, A>('),
  cuts=[('class CScriptBase {',''),('template <class TData>\nstruct CLevelScriptBase',D+'NSCRIPT\n'+D+'CLEVELSCRIPTBASE\n#include "engine/CLevelScriptBase.h"\n')])
import re
t=open(p.O+'00b852f0.cpp').read(); i=t.index('class CEngineSubPrimitiveRenderer {'); j=t.index('\n',i)+1
p.write('00b852f0',t[:i]+D+'CENGINESUBPRIMITIVERENDERER\n'+D+'CENGINESUBPRIMITIVERENDERER_RADIXSORT\n#include "engine/CEngineSubPrimitiveRenderer.h"\ninline bool operator<(const CEngineSubPrimitiveRenderer::CSortElement& a, const CEngineSubPrimitiveRenderer::CSortElement& b) { return a.Key < b.Key; }\n'+t[j:])
