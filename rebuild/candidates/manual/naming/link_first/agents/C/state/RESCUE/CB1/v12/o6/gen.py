"""gen.py: drafts of the thing components (constructor, factory, class-name functions, interface type, deleting destructor)"""
import os,glob
import sys
H=glob.glob(os.environ['L']+'/v12/kt/head_*')[0]+'/rebuild'
def path(a): return os.path.basename(glob.glob(f'{H}/src/compiled/*/*/*_{a}.cpp')[0])
def w(a,t): open(f'src/{a}.cpp','w').write(t)
N='Ego_r.pdb, FableWin.pdb and Ego_d.pdb'
B='#define FABLE_RETAIL_CCHARSTRING\n'
def alloc(a,c,ctor,h,n=29,d=B,size=None):
    w(a,f'''// {c}::Alloc(CThing&) -- the factory of the component for the registry
// Leaf: ?Alloc@{c}@@SIPAVCTCBase@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}, {n} bytes, static, the thing in ecx, compiled for size: operator new 0x00BFEA1A, then the constructor 0x{ctor.upper()}.
// Name: {N}.
{d}#include "engine/{h}.h"
#pragma optimize("s", on)

CTCBase* FABLE_FASTCALL {c}::Alloc(CThing& thing)
{{
    return new {c}(thing);
}}
''')
def cname(a,c,st,vt,h,d=B):
    w(a,f'''// {c}::GetClassTypeName() const -- the class name as a string
// Leaf: ?GetClassTypeName@{c}@@UBE?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}, 16 bytes, `ret 4`, slot 22 of the class table 0x{vt}. Callee: StatGetClassTypeName 0x{st.upper()}.
// Name: {N}.
{d}#include "engine/{h}.h"
#pragma optimize("s", on)

CCharString {c}::GetClassTypeName() const
{{
    return StatGetClassTypeName();
}}
''')
def itype(a,c,vt,e,n,h,d=B):
    w(a,f'''// {c}::GetInterfaceType() const -- the interface type of the component
// Leaf: ?GetInterfaceType@{c}@@UBE?AW4ETCInterfaceType@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}, {n} bytes, slot 21 of the class table 0x{vt}.
// Name: {N}.
{d}#include "engine/{h}.h"
#pragma optimize("s", on)

ETCInterfaceType {c}::GetInterfaceType() const
{{
    return {e};
}}
''')
def ctor(a,c,base,bctor,vt,h,n,init='',note='',d=B,late=0):
    x=f'''// {c}::{c}(CThing&) -- the component of a thing{note}
// Leaf: ??0{c}@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}, {n} bytes, `ret 4`, compiled for size. Class table: 0x{vt} (RTTI .?AV{c}@@).
// Name: {N}.
// Callee: {base}::{base} 0x{bctor.upper()}. The deleting destructor is the compiler's own; its row is this source.
{d}#include "engine/CTCBase.h"
#pragma optimize("s", on)
#include "engine/{h}.h"

{c}::{c}(CThing& thing)
    : {base}(thing){init}
{{
}}
'''
    if late: x=x.replace('#include "engine/CTCBase.h"\n#pragma optimize("s", on)\n','').replace('#include "engine/%s.h"\n'%h,'#include "engine/%s.h"\n#pragma optimize("s", on)\n'%h)
    w(a,x)
def thin(a,f,sym,desc,why):
    w(a,f'''// {desc}
// Leaf: {sym}
// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}, compiled for size.
// Name: {N}.
// Thin row of 0x{f.upper()}: {why}
#include "../src/compiled/{f[:2]}/{f[2:4]}/{path(f)}"
''')
def gg(a,f,c,vt): thin(a,f,f'??_G{c}@@UAEPAXI@Z',f"{c}::`scalar deleting destructor'(unsigned int) -- slot 0 of the class table 0x{vt}",f"the class declares no destructor (both PDBs mark it as the compiler's), and the constructor's file holds the copy.")
def dt(a,f,c): thin(a,f,f'??1{c}@@UAE@XZ',f'{c}::~{c}() -- the destructor that the compiler makes',f"the class declares no destructor (both PDBs mark it as the compiler's), and the constructor's file holds the copy.")
def stat(a,f,c): thin(a,f,f'?StatGetClassTypeName@{c}@@SI?AVCCharString@@XZ',f'{c}::StatGetClassTypeName() -- the class name as a string',"the function is written in the class, and that file holds the copy that GetClassTypeName calls.")
exec(open('rows.py').read())
