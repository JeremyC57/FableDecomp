import glob
def f(a): return glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]
S={'00b39f70':'the destructor','00b8b630':'the constructor','00b8faa0':'the constructor'}
N={'00b39f70':'??1CEnginePrimitiveAttachmentManager@@UAE@XZ','00b8b630':'??0CEngineBillboardGenerator@@QAE@XZ','00b8faa0':'??0CEnginePrimitiveTypeInfo@@QAE@XZ'}
def thin(a,parent,keep,extra='',sub=()):
    t=open(f(a),newline='').read(); c='\r\n' in t; L=t.replace('\r\n','\n').split('\n')
    head='\n'.join(L[:keep])+'\n'; assert all(l.startswith('//') for l in L[:keep]),a
    for o,n in sub: assert head.count(o)==1,(a,o); head=head.replace(o,n)
    rel=f(parent)[len('rebuild/src/'):]; A='0x'+parent.upper()
    o=head+extra+'// Option S thin row: the row of %s %s, %s, stores the class\'s tables, so VC7.1 makes this function there\n//   as a pick-any COMDAT, with retail\'s bytes; it is included below with no code of its own. The row defined that function a second time before,\n//   only to make the compiler write the tables.\n#include "../src/%s"\n'%(S[parent],A,N[parent],rel)
    open(f(a),'w',newline='').write(o.replace('\n','\r\n') if c else o); print(a,len(L),'->',o.count('\n'))
thin('00b3adc0','00b39f70',21)
thin('00b3aad0','00b39f70',8,'// Callees: ??_GCEnginePrimitiveAttachmentManager@@UAEPAXI@Z 0x00B3ADC0 (bound as its ??_E alias).\n',[('vtable 0x012A1A80','vtable 0x012A1AB0')])
thin('00b8c790','00b8b630',8,'// Callees: ??_GCEngineBillboardGenerator@@UAEPAXI@Z 0x00B8C7A0 (bound as its ??_E alias).\n',[('vtable 0x012A3C04','vtable 0x012A3BF4')])
thin('00b8c7a0','00b8b630',7)
C='''// Compiler-generated destructor (EXTRA_RULES 2026-12-19), four conditions: (1) Ego_r.pdb and FableWin.pdb both flag ~CEngineBillboardGenerator compgen=1; (2) the body
//   stores only the tables of its members CPixelShader and CVertexShader and of CShaderBase; (3) the class declares no destructor and the compiler's own equals
//   retail; (4) the PDB spelling, called by slot 0 of the class's table 0x012A3BF4 (0x00B8C7A0).
'''
t=open(f('00b8c7c0')).read().replace('\r\n','\n').split('\n'); k=[i for i,l in enumerate(t) if l.startswith('//   The implicit ??1 is emitted, as in retail, by defining')][0]
thin('00b8c7c0','00b8b630',k,C)
thin('00b8fb50','00b8faa0',8,'// Callees: ??_GCEnginePrimitiveTypeInfo@@UAEPAXI@Z 0x00B8FB60 (bound as its ??_E alias).\n',[('vtable 0x012A3D58','vtable 0x012A3D14')])
thin('00b8fb60','00b8faa0',12)
