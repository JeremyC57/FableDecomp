import subprocess
S='/tmp/claude-0/s/912842151751/scratchpad/'; R=S+'lanes/CB2/r/C_NAVTAB_1/'; W=S+'wt_cb2_h/'
f=[l for l in subprocess.run(['git','-C',W,'ls-files','rebuild/src/compiled/00/4d'],capture_output=True,text=True).stdout.split() if l.endswith('004df365.cpp')][0]
t=open(W+f).read()
i=t.index('// NF399: FABLE_RETAIL_STLP_VECTOR_BASE_DTOR'); j=t.index('#define FABLE_RETAIL_CTCBASE',i)
t=t[:i]+"""// The deleting destructor 0x004DF507 of the interface stands beside its class table; it calls ~vector<const CSteeringAgent*> 0x004DF54F and
// has the empty destructors of both interfaces expanded, as in 0x004DF4E7.
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_CNAVIGATOREXTERNALINTERFACE_INLINE_DTOR
"""+t[j:]
a='    virtual ~CObstacleNavigatorExternalInterface();\n'; assert t.count(a)==1
t=t.replace(a,'    virtual ~CObstacleNavigatorExternalInterface() { }\n')
open(R+'e/004df365.cpp','w').write(t)
