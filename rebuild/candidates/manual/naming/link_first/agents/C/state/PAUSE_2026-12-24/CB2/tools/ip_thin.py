import glob,os
T=[('00bbf180','00bbea70','ParticleSpriteTrailGroup','0x012A5BFC'),('00bc2240','00bc1420','ParticleSpriteGroup','0x012A5E54'),('00bc3be0','00bc3410','ParticleMeshGroup','0x012A61FC'),
('00bc53e0','00bc4cd0','ParticleLineGroup','0x012A6474'),('00bc5f30','00bc5b70','Changer','0x012A662C'),('00bc7ab0','00bc68b0','Text','0x012A676C'),('00bc7ae0','00bc68b0','2DText','0x012A67E4'),
('00bcc320','00bca8b0','SpriteTrail','0x012A6A4C'),('00bcde20','00bcd600','WeaponTrail','0x012A6B24'),('00be1b30','00be1a00','2DParticleGroup','0x012A7E3C')]
D={'00bbf180':'~CEngineInternalPrimitiveParticleGroup','00bc2240':'~CEngineInternalPrimitiveParticleGroup','00bc3be0':'~CEngineInternalPrimitiveParticleGroup','00bc53e0':'~CEngineInternalPrimitiveParticleGroup','00be1b30':'~CEngineInternalPrimitiveParticleGroup','00bc7ae0':'~CEngineInternalPrimitiveText'}
out=[]
def src(a): return glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]
for a,p,c,v in T:
    c='CEngineInternalPrimitive'+c; sym='??_G%s@@UAEPAXI@Z'%c; A='0x'+a.upper(); P='0x'+p.upper()
    if a in D: how='calls %s, the base whose destructor is the whole of this class\'s compiler-made one, then deletes'%D[a]
    elif a=='00bc7ab0': how='has the compiler-made ~%s expanded (the CWideString member at +0x60, then the root base), then deletes'%c
    else: how='calls ~%s, then deletes'%c
    t='''// %s::`scalar deleting destructor'(unsigned int) -- %s when bit 0 of the flags is set
// Leaf: %s
// Retail: Fable.exe (TLC, VC7.1) function @ %s.
// Identity: %s is slot 0 of the vftable %s, which RTTI gives to %s, and stands nowhere else in the image; both FableWin.pdb and Ego_d name the class.
// Option S thin row: the landed unit %s constructs the class, stores its vftable and emits this destructor as a pick-any COMDAT with
//   retail's bytes; it is included below with no code of its own.
#include "../%s"
'''%(c,how,sym,A,A,v,c,P,src(p)[len('rebuild/'):])
    open(src(a),'w',newline='').write(t); out.append(a+'='+sym)
a='00bc7a00'; sym='??1CEngineInternalPrimitiveText@@UAE@XZ'
open(src(a),'w',newline='').write('''// CEngineInternalPrimitiveText::~CEngineInternalPrimitiveText() -- compiler-made: destroys the CWideString Text (+0x60), then the root base stores its vftable
// Leaf: %s
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BC7A00, 19 bytes, thiscall, plain `ret`.
// Identity: its only caller is the deleting destructor of CEngineInternalPrimitive2DText (0x00BC7AE0, slot 0 of the vftable 0x012A67E4). 2DText adds one plain
//   member to CEngineInternalPrimitiveText, so its own destructor is empty and VC7.1 calls the base's from ??_G; no ~CEngineInternalPrimitive2DText is
//   emitted. The base's own ??_G (0x00BC7AB0, vftable 0x012A676C) has the same body expanded. The spelling is in the PDB name sets.
// Option S thin row: the landed unit 0x00BC68B0 constructs both classes and emits this destructor as a pick-any COMDAT with retail's
//   bytes; it is included below with no code of its own.
// Naming: was ??1CEngineInternalPrimitive2DText@@UAE@XZ on a row-local class model.
#include "../%s"
'''%(sym,src('00bc68b0')[len('rebuild/'):])); out.append(a+'='+sym)
open(os.environ['L']+'/ip_ren3.txt','w').write('\n'.join(out)+'\n')
