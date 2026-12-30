"""n11.py : 007c4e80 as a template member, 00708a30 as the implicit destructor of the shared class"""
from n10h import *
ed('007c4e80',('namespace std { template <class T0, class T1> class _List_base; }\nnamespace std { template <class T0> class allocator; }\n','namespace std { template <class T0> class allocator; }\n'),
 ('template <> class _List_base<CIntelligentPointer<CThingCreatureBase>, std::allocator<CIntelligentPointer<CThingCreatureBase> > > { public:\n','template <class T, class A> class _List_base { public:\n'),
 ('typedef std::_List_base<CIntelligentPointer<CThingCreatureBase>, std::allocator<CIntelligentPointer<CThingCreatureBase> > > CRetailList_007c4e80;\n',''),
 ('void CRetailList_007c4e80::clear()\n','template <class T, class A> void std::_List_base<T, A>::clear()\n'))
t=rd(p('007c4e80')).rstrip('\n')+'\ntemplate void std::_List_base<CIntelligentPointer<CThingCreatureBase>, std::allocator<CIntelligentPointer<CThingCreatureBase> > >::clear();\n'; wr(p('007c4e80'),t)
H='rebuild/include/engine/CEnginePrimitiveAnimatingMesh.h'; b=open(W+H,'rb').read(); nl=b'\r\n' if b'\r\n' in b else b'\n'
o=b'    ~CEnginePrimitiveAnimatingMesh();                       // 0x00708A30'+nl; assert b.count(o)==1
os.makedirs(st+'include/engine',exist_ok=True)
open(st+'include/engine/CEnginePrimitiveAnimatingMesh.h','wb').write(b.replace(o,b'#ifndef FABLE_RETAIL_CENGINEPRIMITIVEANIMATINGMESH_IMPLICIT_DTOR_ONE   // opt-in (row 0x00708A30): the PDBs mark it compiler-generated'+nl+o+b'#endif'+nl))
ed('00708a30',('#include "rebuild_abi.h"\n','#include "rebuild_abi.h"\n#define FABLE_RETAIL_CENGINEPRIMITIVEANIMATINGMESH_IMPLICIT_DTOR_ONE\n'),
('''CEnginePrimitiveAnimatingMesh::~CEnginePrimitiveAnimatingMesh()
{
}
''','''namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit the implicit destructor (the row's leaf) as its COMDAT. Never called.
typedef CEnginePrimitiveAnimatingMesh TDestroyed;
void EmitDestructor(TDestroyed* p)
{
    p->TDestroyed::~TDestroyed();
}
}
'''))
t=rd(p('00708a30')); i=t.index('#include'); t=t[:i]+'''// Name: the type records of Ego_r.pdb, Ego_d.pdb and FableWin.pdb mark the destructor of this class compiler-generated.
// Form: the implicit destructor of the shared class with an emission harness, as the landed 0x00754B90.
'''+t[i:]; wr(p('00708a30'),t)
