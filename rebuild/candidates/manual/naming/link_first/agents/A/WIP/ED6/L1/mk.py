"""mk.py : w/LEFT1 = the texts of w/L1m; ADDR.tsv lines of kit C_ONE_LEFT1 (address, name that stays, evidence, names that go, rows)"""
import os,shutil,glob,re
S=os.environ['S']; K='C_ONE_LEFT1'; d='w/LEFT1'; shutil.rmtree(d+'/rebuild',ignore_errors=True); os.makedirs(d,exist_ok=True); shutil.copytree('w/L1m/rebuild',d+'/rebuild')
OUT={'0044a070','007a3bc0','006b6560','00cd27b4','00cd2c1e'}   # left the part (6b: other landed rows hold differing used copies): part 2
for a in OUT: os.remove(glob.glob(d+'/rebuild/src/compiled/*/*/*_%s.cpp'%a)[0])
f=glob.glob(d+'/rebuild/src/compiled/00/69/*_00698b20.cpp')[0]; L=[]          # one unit: the unnamed namespace of 0x00698A30 has one hash then, so both rows hold the same copy
for l in open(f):
    if not l.startswith('//'): break
    if not l.startswith('// Body: '): L.append(l)
open(f,'w').write(''.join(L)+'// Option S thin row: the unit is the row of PushUpManualCameraList 0x00698B50, which holds the one body and has it in place; the pick-any copy stands in its object.\n#include "../src/compiled/00/69/%s"\n'%os.path.basename(glob.glob(d+'/rebuild/src/compiled/00/69/*_00698b50.cpp')[0]))
rows=sorted((set(open('w/L1m/rows').read().split())|{'00ad92e0'})-OUT); open(d+'/rows','w').write('\n'.join(rows)+'\n')
LO={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open(S+'/keep/ED6/LEFTOVERS.tsv')}
N='?%s@?6??SetupBackgroundShaderConstantsAndFog@CEngineWaterRenderer@@AAEXXZ@4%s'
pm='Ego_r.pdb and FableWin.pdb'
A=[('00406880',LO.get('00406880',['']*4)[2] or '?GetDisplayModes@CUserProfileManager@@QBEABV?$vector@VCDisplayModeDesc@@V?$allocator@VCDisplayModeDesc@@@std@@@std@@XZ',pm+' (user_profile_manager.cpp 3450-3452); its only two callers call it on CUserProfileManager::Get()','00406880'),
('01436e68','?GPSimulationManager@NEngineInternal@@3PAVCEngineSimulationManager@@A','all three PDBs','00b806e0 00b812f0 00b814b0 00b81640'),
('0138cba8','_LookFov','static float in all three PDBs; both functions in one unit','0092a8a0 0092ace0'),
('00af5090',LO['00af5090'][2],'the real body in the unit','00af5090 00af56e0'),('00af5430',LO['00af5430'][2],'the real body in the unit','00af5430 00af5770'),
('01437888',N%('colour','VCRGBFloatColour@@A'),'Ego_r.pdb (block static of the function)','00b76bc0 00b7f0f0'),('01437898',N%('light_dot','VC4DVector@@A'),'Ego_r.pdb (block static of the function)','00b76bc0 00b7f0f0'),
('014378a8','??_B?6??SetupBackgroundShaderConstantsAndFog@CEngineWaterRenderer@@AAEXXZ@56','Ego_r.pdb; guard word of the two block statics','00b76bc0 00b7f0f0'),
('0041db84',LO['0041db84'][2],'one unit with its callee','0041cfb2'),
('0082d2d0','?PeekPSimDefinition@CThingBuilding@@QBE?AV?$CDefPointer@$$CBVCSimBuildingDef@@@@XZ',pm,'005154c0 00517500 0051acf0'),
('00773c00',LO['00773c00'][2],pm,'007751a0'),('006b6180',LO['006b6180'][2],pm,'006b6560'),('006b6560',LO['006b6560'][2],'STLport fill over the nested class','006b6560'),
('00a5eb70','??1CVertexShaderInput@@UAE@XZ',pm,'00ab3b10 00ab4690'),('00b2e6c0',LO['00b2e6c0'][2],pm,'00f39d10'),('00cd27b4',LO['00cd27b4'][2],'compiler-generated, from the map unit','00cd27b4 00cd2c1e'),
('00f25f90',LO['00f25f90'][2],'STLport','00f25ca0'),('00b836e0',LO['00b836e0'][2],'STLport','00b83d20'),
('0070c0d0',LO['0070c0d0'][2],pm+' (animate_thing.cpp 72-76)','0070c0d0'),('00698b20',LO['00698b20'][2],pm+' (game_camera_manager.cpp 158-160)','00698b20 00698b50'),
('005ba146',LO['005ba146'][2].rstrip('@')+'@@Z' if not LO['005ba146'][2].endswith('@Z') else LO['005ba146'][2],'STLport','005bb4e6'),('005bb4e6',LO['005bb4e6'][2],'STLport','005bb4e6'),
('004498c0','?GetPlayer@CPlayerManager@@QAEAAVCPlayer@@J@Z',pm,'0044a070'),('008ac970',LO['008ac970'][2],'STLport','0089a6e0'),('00704580',LO['00704580'][2],'the shared class','00a8d8c0'),
('00a8d8c0','??$__copy@PAV?$CCountedPointer@VCScopedMemoryHandle@@@@PAV1@H@std@@YIPAV?$CCountedPointer@VCScopedMemoryHandle@@@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z','STLport __copy; the callers are the constructor and destructor of vector<CCountedPointer<CScopedMemoryHandle> >','00a8d8c0'),
('004ba4e0',LO['004ba4e0'][2],'STLport','007fba20'),('00453554',LO['00453554'][2],'STLport','007a3bc0'),('00ada7e0',LO['00ada7e0'][2],'STLport','00ad92e0 00ad9f10'),
('00ab4690','??_GCVertexShaderInput@@UAEPAXI@Z','compiler-generated','00ab4690'),('00f39d10','??_GCSurfaceCompositor@@UAEPAXI@Z','compiler-generated','00f39d10'),
('00cd2c1e','??_G?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@QAEPAXI@Z','compiler-generated','00cd2c1e'),
('01272580','_PRISON_MINIMAP_CHANGE_Z','file static in all three PDBs (mini_map_display.obj)','00829d20 0082be60'),('01272584','_HEADSMANS_HILL_MINIMAP_CHANGE_Y','file static in all three PDBs (mini_map_display.obj)','00829d20 0082be60')]
A=[q for q in A if q[0] not in OUT|{'006b6180','004498c0','00453554'}]; have={q[0] for q in A}
L=[l for l in open('ADDR.tsv') if l.rstrip('\n').split('\t')[-1]!=K]
for a,n,e,r in A: assert n and not n.endswith('@0@'),(a,n); L.append('\t'.join((a,'B',n,e,'',r,'-','-','ready',K))+'\n')
open('ADDR.tsv','w').writelines(L); print(len(rows),'rows',len(A),'addresses')
open(d+'/flags','w').write('0041cfb2\t/O2 /Oy /W3 /O1 /Oy-\n')
