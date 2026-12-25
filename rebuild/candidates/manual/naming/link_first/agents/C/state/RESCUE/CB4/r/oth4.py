exec(open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/r/oth3.py').read().split("put('009e43b0'")[0])
TX={'00ab7900':('CJoystickDX::GetJoystickDeviceNumber() const -- always device 0','slot 8 of the class table 0x0129EA7C'),
'00ab7930':('CJoystickDX::AddRumble(long, const CJoystick::CInitRumble&, bool) -- empty: the DirectInput joystick has no rumble','slot 17 of the class table 0x0129EA7C'),
'00ab7940':('CJoystickDX::ClearAllRumbles() -- empty','slot 18 of the class table 0x0129EA7C'),
'00a66ac0':('CKeyboard::SetHasInputFocus(bool) -- empty in the base class','slot 3 of the class table 0x0129DBA8'),
'009e4980':("CJoystick::`scalar deleting destructor'(unsigned int)",'slot 9 of the class table 0x0129C0EC')}
_c=com
def com(a): 
    if a in TX: return [f'// {TX[a][0]}',f'// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}, {TX[a][1]}. Name: Ego_r.pdb and FableWin.pdb.']
    return _c(a)
J='#define FABLE_RETAIL_VT_CJOYSTICKDX\n#include "engine/CJoystickDX.h"\n\n'
put('00ab7900','?GetJoystickDeviceNumber@CJoystickDX@@UBEJXZ',J+'long CJoystickDX::GetJoystickDeviceNumber() const\n{\n    return 0;\n}\n')
put('00ab7930','?AddRumble@CJoystickDX@@UAEXJABVCInitRumble@CJoystick@@_N@Z',J+'void CJoystickDX::AddRumble(long, const CJoystick::CInitRumble&, bool)\n{\n}\n')
put('00ab7940','?ClearAllRumbles@CJoystickDX@@UAEXXZ',J+'void CJoystickDX::ClearAllRumbles()\n{\n}\n')
put('00a66ac0','?SetHasInputFocus@CKeyboard@@UAEX_N@Z','#include "stlport/fable_containers.h"\n#include "engine/CInputEvent.h"\n#include "engine/CMaintainedEvent.h"\n#define FABLE_RETAIL_CKEYBOARD\n#include "engine/CKeyboard.h"\n\nvoid CKeyboard::SetHasInputFocus(bool)\n{\n}\n')
LE['00ab5fa0']='??_GCMouseDX@@UAEPAXI@Z'; thin('00ab5fa0','00ab5d00')
LE['009e4980']='??_GCJoystick@@UAEPAXI@Z'; thin('009e4980','009e43b0')
s=open(head('00ab4700')).read()
s=s.replace('class C2DVector { public: float X; float Y; };\n','').replace('typedef unsigned char u8;\n','')
i=s.index('struct CMouseDX\n'); j=s.index('// __fastcall(thisptr'); k=s.index('\n{',j)
s=s[:i]+'void CMouseDX::SetPos(const C2DVector* position)'+s[k:]
for a,b in (('mouseDX->PositionX','Pos.X'),('mouseDX->PositionY','Pos.Y'),('mouseDX->CachedPositionX','NonExclusiveOldMouseX'),('mouseDX->CachedPositionY','NonExclusiveOldMouseY'),('mouseDX->DisableCursorWarp != 0','ExclusiveMode')): s=s.replace(a,b)
s=s.replace('#define FABLE_RETAIL_CSYSTEMMANAGER\n','#define FABLE_RETAIL_CMOUSE\nclass CSurface;\n#include "engine/CMouseDX.h"\n#define FABLE_RETAIL_CSYSTEMMANAGER\n',1).replace('// Retail:','// Leaf: ?SetPos@CMouseDX@@UAEXPBVC2DVector@@@Z\n// Retail:',1)
s=s.replace('// Layout: CMouseDX PositionX +0x3414, PositionY +0x3418, CachedPositionX +0x3434, CachedPositionY +0x3438, DisableCursorWarp +0x343c.','// Layout: engine/CMouseDX.h: Pos +0x3414, NonExclusiveOldMouseX +0x3434, NonExclusiveOldMouseY +0x3438, ExclusiveMode +0x343c.').replace('// Self-contained: engine structs inlined, engine helpers/globals extern-declared.\n','')
open(K+'src/00ab4700.cpp','w').write(s)
