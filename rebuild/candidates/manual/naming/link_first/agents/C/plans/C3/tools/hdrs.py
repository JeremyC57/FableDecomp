"""hdrs.py: the shared header edits, applied to copies in the overlay tmp/hov (every other file is a link to the worktree). Each: header, exact old line(s), new text, entries."""
import os,sys
D=os.path.dirname(os.path.dirname(os.path.abspath(__file__))); O=D+'/tmp/hov/rebuild/include/'; W=os.environ['FABLE_ROOT']+'/rebuild/include/'
H=[
('engine/CTCScriptedControl.h','    virtual ~CActionBase();                                              // slot 0  0x007185B0 (scalar deleting)\n',
 '    // Implicit destructor (both PDBs: compiler-generated): slot 0 is the scalar deleting destructor 0x007185B0, derived classes call ~CBaseClassNonCopyable 0x0099A300.\n',(120,)),
('engine/NTCScriptedControl_CActionDropGenericBox.h','    virtual ~CActionDropGenericBox();\n','    // Implicit destructor (PDB: compiler-generated).\n',(121,)),
('engine/NTCScriptedControl_CActionTurnToFacePosition.h','    virtual ~CActionTurnToFacePosition();\n','    // Implicit destructor (PDB: compiler-generated).\n',(122,)),
('engine/CEnginePrimitiveManager2DParticleGroup.h','CEnginePrimitiveManagerParticleGroup(scenes) { }\n    virtual ~CEnginePrimitiveManager2DParticleGroup();\n','CEnginePrimitiveManagerParticleGroup(scenes) { }\n    // Implicit destructor (PDB: compiler-generated).\n',(124,)),
('engine/CEnginePrimitiveManager2DParticleGroup.h','    virtual ~CEnginePrimitiveManagerParticleGroup();\n','    // Implicit destructor (PDB: compiler-generated).\n',(124,)),
('engine/CPixelShader.h','    virtual CCharString GetDebugName() const;                            // slot 1  ?GetDebugName@CPixelShader@@UBE?AVCCharString@@XZ\n',
 '    // slot 1 is CShaderBase::GetDebugName 0x00987CF0: the class table 0x00987E20 stores that address, no override in retail.\n',(14,)),
('engine/CVertexShader.h','    virtual CCharString GetDebugName() const;                            // slot 1  ?GetDebugName@CVertexShader@@UBE?AVCCharString@@XZ\n',
 '    // slot 1 is CShaderBase::GetDebugName 0x00987CF0, no override in retail.\n',(16,)),
('engine/CSystemManager.h',' bool IsApplicationActive();\n bool HasInputFocus();\n',' bool IsApplicationActive();\n bool IsApplicationInputFocus();                                         // 0x009A4FB0 (FableWin / Ego_r spelling)\n',(334,)),
('engine/CJoystickDX.h','GFGetSystemManager()->HasInputFocus()','GFGetSystemManager()->IsApplicationInputFocus()',(334,)),
('engine/CEngineSubPrimitiveBoundingBox.h','#else\n virtual ~CEngineSubPrimitiveBoundingBox();\n','#elif !defined(FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS)\n virtual ~CEngineSubPrimitiveBoundingBox();\n',(127,)),
]
if __name__=='__main__':
    for h,o,n,i in H:
        p=O+h; t=open(p,encoding='latin1',newline='').read()
        if t.count(o)!=1 and t.count(n)==1: print(h,'done already'); continue
        crlf='\r\n' in t; 
        if crlf: o,n=o.replace('\n','\r\n'),n.replace('\n','\r\n')
        if t.count(o)!=1: print(h,'NOT FOUND',t.count(o)); continue
        if os.path.islink(p): os.unlink(p)
        open(p,'w',encoding='latin1',newline='').write(t.replace(o,n)); print(h,'edited')
