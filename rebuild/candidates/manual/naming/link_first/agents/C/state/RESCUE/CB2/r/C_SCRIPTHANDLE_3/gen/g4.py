import sys,glob,os; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_SCRIPTHANDLE_3/gen')
from g3 import *
for f in glob.glob(R+'var/*'): os.remove(f)
def pred(n,m):
    c='inline NScript::%s::%s(const CScriptThing& thing) : Thing(thing) { }\n'%(n,n); d='inline NScript::%s::~%s() { }\n'%(n,n)
    f='FABLE_FORCEINLINE NScript::%s::~%s() { }\n'%(n,n)
    G=lambda k:'#pragma inline_depth(%d)\n'%k+f+'#pragma inline_depth()\n'
    FC=c.replace('inline','FABLE_FORCEINLINE',1)
    P=lambda k,x:'#pragma inline_depth(%d)\n'%k+x+'#pragma inline_depth()\n'
    return {'m':P(1,FC),'n':P(1,FC)+G(0),'o':P(1,FC)+G(1),'p':P(2,FC),'q':P(1,FC)+d,'j':c+G(0),'k':c+G(1),'l':c+G(2),'g':c+f,'h':c.replace('inline','FABLE_FORCEINLINE',1)+f,'i':'#pragma inline_depth(0)\n'+c+'#pragma inline_depth()\n','a':c,'b':c+d,'c':'#pragma inline_depth(1)\n'+c+'#pragma inline_depth()\n','d':'#pragma inline_depth(1)\n'+c+'#pragma inline_depth()\n'+d,'e':'#pragma inline_depth(2)\n'+c+'#pragma inline_depth()\n','f':'#pragma inline_depth(2)\n'+c+'#pragma inline_depth()\n'+d}[m]
PS,BS=sys.argv[1].split(','); HS=sys.argv[2]; CS=sys.argv[3]
for a in sys.argv[4:]:
    inc,sw,decl,body,kind=Q[a]; n='CIsThingConscious' if a=='00ef3f00' else 'CIsThingAlive'
    sw=[x for x in sw if x!='EMPTY_SCRIPT_ALIVE_CTOR_PASS31']; decl='\n'.join(l for l in decl.split('\n') if 'inline NScript::CIsThing' not in l)
    named=body.replace('SetPredicate(%s(Me));'%n,'{\n        %s filter(Me);\n        SetPredicate(filter);\n    }'%n)
    for h,c,p,b in itertools.product(HS,CS,PS,BS):
        pre=D(*BASE,*sw,HT,'SCRIPT_MOVE_ENUM','CPREDICATEBASE_NOVTABLE',*((STB+'OUTOFLINE_DTOR',) if h=='o' else ()),*(('CSCRIPTTHING_IMPLICIT_COPY',) if c=='3' else ()),*MOV)+I('fable_string.h','engine/CCountedPointer.h','engine/CScriptThing.h','engine/CScriptGameResourceObjectScriptedThingBase.h',*inc,*INC1,'engine/ETextGroupSelectionMethod.h',*RET)+(CPY if c=='1' else '')+pred(n,p)+(CPY if c=='4' else CPYF if c=='5' else '')+decl
        st='SetPredicate(%s(Me));'%n
        bd={'t':body,'n':named,'1':body.replace(st,st+'\n#pragma inline_depth()').replace('TRetVoid _Fail_Val;\n    '+st,'TRetVoid _Fail_Val;\n#pragma inline_depth(1)\n    '+st),'2':body.replace(st,st+'\n#pragma inline_depth()').replace('TRetVoid _Fail_Val;\n    '+st,'TRetVoid _Fail_Val;\n#pragma inline_depth(2)\n    '+st)}[b]
        var(a,h+c+p+b,pre,bd,'')
