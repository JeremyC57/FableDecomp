import sys,os; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
T={('01223d40','0122a4f0'):'#define FABLE_RETAIL_CAFILE\n#define FABLE_RETAIL_CAFILE_DEBUGREADONLYDRIVES\n#include "stlport/fable_map.h"\n#include "engine/CAFile.h"\n\nstd::set<char> CAFile::DebugReadOnlyDrives;   // 0x013BCA04\n',
('01224290','0122aa00'):'#define FABLE_RETAIL_CTEXTURE\n#define FABLE_RETAIL_CTEXTURE_BLANKTEXTURE\n#include "engine/CCountedPointer.h"\n#include "engine/CTexture.h"\n\nCCountedPointer<CTexture> CTexture::BlankTexture;   // 0x013CB4FC\n',
('012240c0','0122a7c0'):'#include "stlport/fable_map.h"\n\nnamespace NProfileTimer {\nclass CProfilingInfo { public:\n    unsigned char m_data[0x14];\n    ~CProfilingInfo();\n};\nstd::map<long, CProfilingInfo> ProfilingInfo;   // 0x013CA86C\n}\n',
('0121a110','01228a50'):'class CDirtyDiscError { public:\n    CDirtyDiscError() { }\n    ~CDirtyDiscError() { }\n};\nstatic CDirtyDiscError error;\n'}
for (i,d),t in T.items():
    for a,leaf in ((i,'_$E1'),(d,'_$E2')):
        fresh(a); wr(path(a),'// Leaf: %s\n'%leaf+t,'\n')
