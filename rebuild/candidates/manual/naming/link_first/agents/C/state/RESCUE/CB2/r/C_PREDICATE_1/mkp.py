import os
R=os.environ['L']+'/r/C_PREDICATE_1/'
AND2='CPredicate_And<CIsThingAlive,CIsThingAlive>'
def T(n): return AND2 if n==2 else 'CPredicate_And<%s,CIsThingAlive>'%T(n-1)
def M(n): return '?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@' if n==2 else '?$CPredicate_And@V%sVCIsThingAlive@2@@NScript@@'%M(n-1)
W={3:'three',4:'four',5:'five'}
D={
3:dict(a='00EF6F40',n=85,what='''own vtable, the nested two-term
// predicate copied inline (its vtable, then its two CIsThingAlive terms), then the third term''',
 cal='''// Callee: CScriptThing::CScriptThing(const CScriptThing&) @ 0x004ABE90 (x3).''',
 vt='''// Vtables (script module, no RTTI): 0x012F6628 = this instantiation, 0x012E1B70 = the nested two-term predicate (its own copy
// constructor @ 0x00EF5C00 is expanded here), 0x012C32F0 = CIsThingAlive.''',
 lay='''// Layout: vptr, nested predicate +0x04 (vptr, CIsThingAlive +0x08 / +0x18), CIsThingAlive +0x28 (0x38 bytes).''',
 more='''// The deeper instantiations @ 0x00EF6FE0 / 0x00EF7060 call this copy (it is past the inliner's size budget).'''),
4:dict(a='00EF6FE0',n=52,what='''own vtable, the nested three-term
// predicate copied by a call (0x00EF6F40), then the fourth CIsThingAlive term inline''',
 cal='''// Callees: the three-term copy constructor @ 0x00EF6F40, CScriptThing::CScriptThing(const CScriptThing&) @ 0x004ABE90.''',
 vt='''// Vtables (script module, no RTTI): 0x012F6780 = this instantiation, 0x012C32F0 = CIsThingAlive.''',
 lay='''// Layout: vptr, nested predicate +0x04 (0x38 bytes), CIsThingAlive +0x3c (0x4c bytes).''',more=''),
5:dict(a='00EF7060',n=78,what='''own vtable, the nested four-term
// predicate copied inline (its vtable, the three-term predicate by a call @ 0x00EF6F40, its fourth term), then the fifth term''',
 cal='''// Callees: the three-term copy constructor @ 0x00EF6F40, CScriptThing::CScriptThing(const CScriptThing&) @ 0x004ABE90 (x2).''',
 vt='''// Vtables (script module, no RTTI): 0x012F678C = this instantiation, 0x012F6780 = the nested four-term predicate (its copy
// @ 0x00EF6FE0 is expanded here), 0x012C32F0 = CIsThingAlive.''',
 lay='''// Layout: vptr, nested predicate +0x04 (0x4c bytes), CIsThingAlive +0x50 (0x60 bytes).''',more='')}
for n,d in D.items():
    dtor={4:'0x00EF6D90',5:'0x00EF6DE0'}.get(n); g={4:'0x00EF6E40, 90 bytes',5:'0x00EF6EA0, 30 bytes'}.get(n)
    t='''// NScript::%s::CPredicate_And(const CPredicate_And&)
// -- implicit copy constructor of the %s-term script predicate: %s
// Leaf: ??0%sQAE@ABV01@@Z
// Inline-budget: #pragma inline_depth(0) in MakeCopy -- the copy constructor is wanted as a function; without it `new T(other)` expands it.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x%s, length %d bytes (+ int3 padding).
%s
%s
// The class names come from the operator&& instantiation @ 0x00C1C810.
%s
'''%(T(n),W[n],d['what'],M(n),d['a'],d['n'],d['cal'],d['vt'],d['lay'])
    if d['more']: t+=d['more']+'\n'
    t+='''class CCPPointerInfo;
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CPREDICATE_AND_INLINE_DTOR
#include "engine/CScriptThing.h"
#include "engine/CIsThingAlive.h"
#include "engine/CPredicate_And.h"

namespace NScript {
typedef CPredicate_And<CIsThingAlive, CIsThingAlive> CPredicate_And2;
'''
    for k in range(3,n+1): t+='typedef CPredicate_And<CPredicate_And%d, CIsThingAlive> CPredicate_And%d;\n'%(k-1,k)
    t+='''
namespace {
// Scaffolding, never called: the copy constructor is implicit, so only a use of it makes VC7.1 write it.
template <class T> T* MakeCopy(const T& other)
{
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
    return new T(other);
#ifdef _MSC_VER
#pragma inline_depth()
#endif
}
'''
    if dtor: t+='''
// Scaffolding, never called: names the complete destructor, which Fable.exe has as a function of its own (%s). With this
// reference VC7.1 writes the deleting destructor in the vtable as Fable.exe has it (%s).
template <class T> void End(T& predicate) { predicate.T::~T(); }

template void End(CPredicate_And%d&);'''%(dtor,g,n)
    t+='\ntemplate CPredicate_And%d* MakeCopy(const CPredicate_And%d&);\n}\n}\n'%(n,n)
    open(R+'e/%s.cpp'%d['a'].lower(),'w').write(t)
