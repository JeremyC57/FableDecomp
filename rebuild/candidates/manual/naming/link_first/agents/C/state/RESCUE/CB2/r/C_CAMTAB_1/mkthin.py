# mkthin.py : thin rows of the camera kit (row, parent, name); comments of HEAD kept, the Leaf line is the new name
import re,sys
exec(open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_CAMTAB_1/mksrc2.py').read().split("CT='CGame")[0])
N='@NCameraModes@@'; G=lambda c:'??_G'+c+N+'UAEPAXI@Z'; D=lambda c:'??1'+c+N+'UAE@XZ'; M='CScriptModule'
LF='?$CPhysicsLeaf@VCPhysicsTargetModelGoTo@NCameraModes@@VCPhysicsForceModel%s@2@VCPhysicsCoord%s@2@'
T=[('005ed120','005ed070',D(M+'Base')),('005ed150','005ed070',G(M+'Base')),('005ed210','005ed190',D(M+'GoToLookInDirection')),('005ed3e0','005ed190',G(M+'GoToLookInDirection')),
('00852490','008530b0','??0CScriptModuleSelfTerminateBase@NCameraModes@@QAE@J@Z'),('00854310','008530b0',D(M+'SelfTerminateBase')),('00854410','008530b0',G(M+'SelfTerminateBase')),
('00854380','00852560',D(M+'FOVZoom')),('00854480','00852560',G(M+'FOVZoom')),('00854500','008530b0',G(M+'OpenChest')),('00853120','008530b0','??0CScriptModuleUseLamp@NCameraModes@@QAE@ABVCThing@@0J@Z'),('00853190','008530b0','??0CScriptModuleOpenGate@NCameraModes@@QAE@ABVCThing@@J@Z'),('00854540','008530b0',G(M+'UseLamp')),
('0069de00','0069de30',G('CStringAndCageBase')),('0084fc20','00850580',G('CSubComponentBase')),('00850670','00850580',G(LF%('GotoOutsideSimple','Cartesian'))),('0085ca40','0085c950',G(LF%('Rigid','Rigid'))),
('0087b660','00879620',D('CProjectileWeapon')),
# rows to be added: stand-in names in table slots
('00718810','00852d10',G(M+'GoToLookAt')),('00854450','00852d90',G(M+'TransitionBetweenPoints')),('005ed420','005ed240',G(M+'TavernGame')),('008aaed0','008aae80',G(M+'Dolly')),('008aaf30','008aaef0',G(M+'DollyThing')),
('007ab4b0','007ab450',G(M+'CameraOnAStick')),('008545b0','008525f0',G(M+'FullTransition')),('008545d0','00852710',G(M+'Spline')),('00854580','008530b0',G(M+'OpenGate')),
('0069e700','00699b00',G('CScriptedControl')),('0069dfe0','00699b00','??0CScriptedControl@NCameraModes@@QAE@AAVCGameCameraManager@@ABV?$CDefPointer@$$CBVCCameraModeDef@@@@AAV?$CCountedPointer@VCScriptModuleBase@NCameraModes@@@@@Z'),('0087b640','00879620',G('CProjectileWeapon')),('00873490','00873200',G('CZTargetNew')),('00873b40','008738f0',G('CFirstPerson')),('00874e70','00874e00',G('CPCMouseLook')),
('00873b20','00873a10',G('CSimplePointBase')),('0069e6b0','0069de30',G('CStringAndCage')),('008734c0','008733d0',G('CSACCombat')),('0056e1f0','0056e0e0',G('CBase')),('00637830','00636e90',G('CMoveOnCylinder')),('0056d6e0','0056e0e0','??1CPhysicsState@NCameraModes@@QAE@XZ'),('0056cf20','0056e0e0','??1?$_List_base@U?$pair@VC3DVector@@M@std@@V?$allocator@U?$pair@VC3DVector@@M@std@@@2@@std@@QAE@XZ'),('00874cc0','00874e00','??1?$_List_base@VC2DVector@@V?$allocator@VC2DVector@@@std@@@std@@QAE@XZ')]
if __name__=='__main__':
    for a,p,n in T:
        h=[l for l in head(a) if not re.match(r'// Leaf:',l)] or ['// (no comment at HEAD)']
        h.insert(1,'// Leaf: '+n); h.append('// TU: thin row of 0x%s, whose object makes this function. No code of its own.'%p.upper())
        open(C+'e/%s.cpp'%a,'w',encoding='latin-1').write('\n'.join(h)+'\n#include "../src/compiled/%s/%s/%s"\n'%(p[:2],p[2:4],fs[p].split('/')[-1]))
    print(len(T))
