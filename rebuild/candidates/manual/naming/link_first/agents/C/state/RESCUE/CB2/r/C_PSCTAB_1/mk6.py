import subprocess,re
S='/tmp/claude-0/s/912842151751/scratchpad/'; W=S+'wt_coord/'
fl=subprocess.run(['git','-C',W,'ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout.split()
P={re.search(r'_([0-9a-f]{8})\.cpp$',f).group(1):f for f in fl if re.search(r'_([0-9a-f]{8})\.cpp$',f)}
DD="`scalar deleting destructor'(unsigned int flags)"
N='NParticleEngine::'; free=' Then the object is freed when bit 0 of flags is set.'
T={
'00afe5a0':('00afbbd0',N+'CPSCRenderSprite::'+DD+' -- the destructor 0x00AFBBD0.'+free,'??_GCPSCRenderSprite@NParticleEngine@@UAEPAXI@Z',30,'Slot 0 of class table 0x0129F67C','destructor'),
'00b05ad0':('00b017f0',N+'CPSCRenderMesh::'+DD+' -- the destructor 0x00B017F0.'+free,'??_GCPSCRenderMesh@NParticleEngine@@UAEPAXI@Z',30,'Slot 0 of class table 0x0129F96C','destructor'),
'00b0a140':('00b09360',N+'CPSCSingleSprite::'+DD+' -- the destructor.'+free,'??_GCPSCSingleSprite@NParticleEngine@@UAEPAXI@Z',30,'Slot 0 of class table 0x0129FB84','constructor'),
'00af7b40':('00af7a90',N+'CParticle::'+DD+" -- the destructor 0x00AF7B60. Then the object goes back to the particle heap through the class's own operator delete 0x00AF8650 when bit 0 of flags is set.",'??_GCParticle@NParticleEngine@@UAEPAXI@Z',28,'Slot 0 of class table 0x0129F4F0','constructor'),
'00af19a0':('00af1480',N+'CParticleEmitterInfo::CEmitterData::CEmitterData(CParticleEmitterInfo& owner) -- the CResource base, two empty counted pointers, the owner','??0CEmitterData@CParticleEmitterInfo@NParticleEngine@@QAE@AAV12@@Z',41,'No call in Fable.exe reaches it: 0x00AF1480 and 0x00AF1550 have it in place','function'),
'00af1bd0':('00af1480',N+'CParticleEmitterInfo::CEmitterData::'+DD+' -- the two counted pointers (0x00AE94A0, 0x009A4400) and the CResource base 0x009FC550.'+free,'??_GCEmitterData@CParticleEmitterInfo@NParticleEngine@@UAEPAXI@Z',48,'Slot 0 of class table 0x0129F354','function'),
'00af10c0':('00af0380',N+'CParticleEmitter::'+DD+' -- the destructor 0x00AF10E0.'+free,'??_GCParticleEmitter@NParticleEngine@@UAEPAXI@Z',30,'Slot 0 of class table 0x0129F348','constructor'),
'006e2550':('00af0380',N+'CParticleUpdateParameters<unsigned long, unsigned long>::'+DD+' -- the destructor 0x006E2500.'+free,'??_G?$CParticleUpdateParameters@KK@NParticleEngine@@UAEPAXI@Z',30,'Slot 0 of class table 0x0125FFDC','constructor'),
'00af8a70':('00af87c0','CDynamicObjectHeap<156, 2100>::'+DD+' -- Release() 0x00AF8860 and the base destructor 0x00F36C90.'+free,'??_G?$CDynamicObjectHeap@$0JM@$0IDE@@@UAEPAXI@Z',43,'Slot 0 of class table 0x0129F644','constructor'),
'00af1ce0':('00af15b0','std::__copy for NParticleEngine::CParticleEmitterInfo -- copy the records [first, last) to result, last - first times (each Data is a counted pointer)','??$__copy@PAVCParticleEmitterInfo@NParticleEngine@@PAV12@H@std@@YIPAVCParticleEmitterInfo@NParticleEngine@@PAV12@00ABUrandom_access_iterator_tag@0@PAH@Z',107,'Called by 0x00AF15B0 and 0x00AF2170','function'),
'00af21e0':('00af1600',N+'CParticleDataBank::'+DD+' -- the destructor 0x00AF1600.'+free,'??_GCParticleDataBank@NParticleEngine@@UAEPAXI@Z',30,'Slot 0 of class table 0x0129F38C','destructor'),
'00af2160':('00af1600',N+"CParticleDataBank::`vector deleting destructor' `adjustor{356}' -- the entry of the CResourceBank part: `this` goes back by 0x164, then the deleting destructor 0x00AF21E0",'??_ECParticleDataBank@NParticleEngine@@WBGE@AEPAXI@Z',11,'Slot 0 of class table 0x0129F380 (the CResourceBank part, object locator offset 0x164)','destructor'),
}
if __name__=='__main__':
    for a,(d,t,leaf,n,slot,kind) in T.items():
        s='// '+t+'\n// Leaf: '+leaf+'\n// Retail: Fable.exe (TLC, VC7.1) @ 0x'+a.upper()+(', %d bytes. '%n if n else '. ')+slot+'.\n'
        s+='// Class (account C, 2026-12-27): the object of the '+kind+' 0x'+d.upper()+' writes this function'+('' if a in ('00af19a0','00af1ce0') else ' together with the class table')+', so this row\n//   includes that file and has no code of its own.\n'
        s+='#include "../'+P[d].replace('rebuild/','',1)+'"\n'
        open(S+'lanes/CB2/r/C_PSCTAB_1/e/%s.cpp'%a,'w').write(s)
