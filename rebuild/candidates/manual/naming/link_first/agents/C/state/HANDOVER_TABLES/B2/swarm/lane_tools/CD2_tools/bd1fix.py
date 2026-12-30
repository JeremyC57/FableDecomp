# bd1fix.py: hand sentences of C_BASEDTOR_1's README after readme_tab.py
import os,re
p=os.environ['KITS']+'/C_BASEDTOR_1/README.md'; t=open(p).read()
def s(rx,b):
    global t
    t,n=re.subn(rx,lambda m:b,t,flags=re.S); assert n==1,(n,rx)
s(r"^# [^\n]*","# C_BASEDTOR_1: 18 rows call ~CBaseClass, ~CScriptGameResourceObjectScriptedThingBase and the constructor of CBaseObject by their real names")
s(r"\*\*Problem\.\*\*.*?(?=\n\*\*Edits\*\*)","""**Problem.** These rows call a destructor or a constructor of a base class under a made-up name. Fourteen call 0x0099A2E0 as `?Dtor@<class>@@QAEXXZ` or `??1CBase_0099a2e0@@QAE@XZ`; retail's name is `??1CBaseClass@@UAE@XZ`. Four script rows call 0x0099A380 (`??0CBaseObject@@IAE@XZ`) and 0x007E74D0 (`??1CScriptGameResourceObjectScriptedThingBase@@UAE@XZ`), and store the class table 0x0127094C, through a local class `ScriptResource`. A made-up name has no definition: in a link the call finds nothing.
""")
s(r"- Body: `[^\n]*`","- Body: `Name-risk work, account C with the text of account A (RS1 base destructor and base constructor under their real names). Fourteen rows call 0x0099A2E0 as ??1CBaseClass@@UAE@XZ through the shared engine/CBaseClass.h; four script rows use the shared CScriptGameResourceObjectScriptedThingBase in place of a local class. Two descriptive destructors become virtual with their base (QAE to UAE). No own function changes its bytes.`")
s(r"(?<=- Queue subject: )`[^\n]*`","`land: 18 rows call the base class destructor and constructor by their real names (C_BASEDTOR_1)`")
open(p,'w').write(t)
