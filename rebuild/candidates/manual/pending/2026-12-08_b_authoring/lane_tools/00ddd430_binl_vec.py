# vec.py <trace.txt>...: per-callee decision vectors (path+r) for the callees that decide this row
import sys,re
keys=[('~STB','??1CScriptGameResourceObjectScriptedThingBase@@UAE@XZ'),('STBctor','??0CScriptGameResourceObjectScriptedThingBase@@QAE@XZ'),
('~CP<STB>','??1?$CCountedPointer@VCScriptGameResourceObjectScriptedThingBase@@@@QAE@XZ'),('map[]','??A?$map@VCCharString@@VCScriptGameResourceObjectScriptedThingBase'),
('~map','??1?$map@VCCharString@@VCScriptGameResourceObjectScriptedThingBase'),('mapctor','??0?$map@VCCharString@@VCScriptGameResourceObjectScriptedThingBase'),
('Rbctor','??0?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase'),
('STBop=','??4CScriptGameResourceObjectScriptedThingBase@@QAEAAV0@ABV0@@Z'),('GROop=','??4CScriptGameResourceObjectBase@@QAEAAV0@ABV0@@Z'),
('ShareData','?ShareData@?$CCountedPointer@VCScriptGameResourceObjectScriptedThingBase'),('ReleaseData','?ReleaseData@?$CCountedPointer@VCScriptGameResourceObjectScriptedThingBase'),
('~Movie','??1CScriptGameResourceObjectMovieBase@@UAE@XZ'),('~CP<Movie>','??1?$CCountedPointer@VCScriptGameResourceObjectMovieBase@@@@QAE@XZ'),
('~CTimer','??1CTimer@@QAE@XZ')]
for f in sys.argv[1:]:
    L=[l.split() for l in open(f).read().splitlines()[1:]]
    out=[]
    for k,n in keys:
        v=''.join((x[1]+('1' if x[2]=='r=1' else '0')) for x in L if len(x)>3 and x[-1].startswith(n))
        out.append(f"{k}={v}")
    print(f.split('/')[-1], ' '.join(out))
