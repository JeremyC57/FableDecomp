F='FableWin.pdb (one PDB); the overrides in Ego_r.pdb have the same signature'; T2='Ego_r.pdb and FableWin.pdb'; P='NParticleEngine::'
def s(a,m,n,k,vt,pdb): return (a,m,n,'slot %d of the vftable %s; %s'%(k,vt,pdb),None)
T=[s('00af29c0',P+'CPSCBase','StartUpdate',8,'0x0129F96C (and of 0x0129F3F4 0x0129F67C 0x0129FC1C 0x012A002C 0x012A04AC 0x012A0624 0x012A09BC)',F),
s('00af29d0',P+'CPSCBase','Update',9,'0x0129F96C (and of 0x0129F3F4 0x0129F67C 0x012A0374 0x012A0934 0x012A0B14)',F),
s('00b1db00',P+'CPSCDecalRenderer','Update',9,'0x012A09BC',T2),
s('00b1ba10',P+'CPSCDecalRenderer','WriteBinary',16,'0x012A09BC',T2),
s('00b1b810',P+'CPSCDecalRenderer','DatabaseCopy',18,'0x012A09BC',T2),
s('00afe480',P+'CPSCRenderSprite','GetGUIName',6,'0x0129F67C',T2),
s('007f5070','CTCStockItem','FrameUpdate',9,'0x01240C1C',T2)]
G='`scalar deleting destructor\''
T+=[('00b05ad0','NParticleEngine::CPSCRenderMesh',G,'slot 0 of the vftable 0x0129F96C; Ego_d.pdb (one PDB)',None),
('00b1ffa0','NParticleEngine::CPSCDecalRenderer',G,'slot 0 of the vftable 0x012A09BC; Ego_r.pdb (one PDB)',None),
('00afe5a0','NParticleEngine::CPSCRenderSprite',G,'slot 0 of the vftable 0x0129F67C; Ego_d.pdb (one PDB)',None),
('004de431','CTCStockItem',G,'slot 0 of the vftable 0x01240C1C; Ego_d.pdb (one PDB)',None)]
WHY={}
