import glob
S='/tmp/claude-0/s/912842151751/scratchpad/'; K=S+'lanes/CB4/in/O_OTH/'; R='rebuild/src/compiled/'
def head(a): return glob.glob(R+f'*/*/*_{a}.cpp')[0]
def com(a,drop=('Types that the virtual','Unit:')): return [l.rstrip() for l in open(head(a)) if l.startswith('//') and not any(d in l for d in drop)]
LE={'00ab64e0':'??0CKeyboardDX@@QAE@AAVCInputManagerDX@@_N@Z','00ab6a50':'??_GCKeyboardDX@@UAEPAXI@Z','00ab7850':'??0CJoystickDX@@QAE@AAVCInputManagerDX@@_N@Z','00ab7950':'??_GCJoystickDX@@UAEPAXI@Z'}
def leaf(c,n): return [c[0],'// Leaf: '+n]+[l for l in c[1:] if not l.startswith('// Leaf:')]
def thin(a,home):
    c=leaf([l for l in com(a) if not any(w in l for w in ('base is modelled','modelled locally','(engine/CKeyboard.h, sizeof'))],LE[a]); i=head(home)[len(R):]
    open(K+f'src/{a}.cpp','w').write('\n'.join(c)+f'\n// Thin row: the function stands in the unit of 0x{home.upper()}, which writes the class table; no code of its own here.\n#include "../src/compiled/{i}"\n')
t=open(K+'src/00ab5fc0.cpp').read(); t=t[t.index('// Unit:'):]
open(K+'src/00ab5fc0.cpp','w').write('\n'.join(com('00ab5fc0'))+'\n'+t)
thin('00ab64e0','00ab5fc0'); thin('00ab6a50','00ab5fc0')
j=open(head('00ab7850')).read(); b=j[j.rindex('\nCJoystickDX::CJoystickDX(')+1:].rstrip()+'\n'; b=b.replace(' : CJoystick((CInputManager&)inputManager, exclusiveMode)',' : CJoystick((CInputManager&)inputManager, exclusiveMode), InputManagerDX(&inputManager)') if 0 else b
d=open(head('00ab6a90')).read(); d=d[d.rindex('CJoystickDX::~CJoystickDX()'):]
open(K+'src/00ab6a90.cpp','w').write('\n'.join(com('00ab6a90'))+'''
// Unit: the constructor 0x00AB7850 stands here too, because Fable.exe has this destructor expanded in the deleting destructor 0x00AB7950 of the class table 0x0129EA7C.
#define FABLE_RETAIL_VT_CJOYSTICKDX
#include "engine/CJoystickDX.h"

'''+b+'\n'+d)
thin('00ab7850','00ab6a90'); thin('00ab7950','00ab6a90')
