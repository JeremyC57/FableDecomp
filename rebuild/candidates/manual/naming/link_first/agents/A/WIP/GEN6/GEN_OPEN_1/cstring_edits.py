# the four rows of GEN_OPEN_1 with a local CString take engine/CString.h
import re,subprocess
H='#define FABLE_RETAIL_CSTRING_BUILDERS\n#define FABLE_RETAIL_CSTRING_ALLOCCOPY\n#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR\n#include "engine/CString.h"              // CString over the nil characters 0x0139C900, its stream builders; CDebugBreak 0x00C16750\n'
for a in '00c62c70 00c62e60 00c4c8b0 00c4cab0'.split():
    p=subprocess.run(['git','ls-files','rebuild/src/compiled/*_%s.cpp'%a],capture_output=True,text=True).stdout.split()[0]
    raw=open(p,newline='').read(); crlf='\r\n' in raw; t=raw.replace('\r\n','\n')
    t,n1=re.subn(r'class CString \{ public:.*?\n\};\n',lambda m:'',t,count=1,flags=re.S)
    t,n2=re.subn(r'struct CDebugBreak \{.*?\n\};\n',lambda m:'',t,count=1,flags=re.S)
    t,n3=re.subn(r'extern char\* _afxPchNil;[^\n]*\n','',t)
    assert (n1,n2,n3)==(1,1,1),(a,n1,n2,n3)
    if a=='00c62e60': t=t.replace('CString s(_afxPchNil); ','CString s;             ').replace('s.m_pBuffer','s.m_pchData')
    i=t.index('#include "libpk') if a!='00c62c70' else t.index('void* __cdecl operator new')
    t=t[:i]+H+t[i:]; t=re.sub(r'\n\n\n+','\n\n',t)
    open(p,'w',newline='').write(t.replace('\n','\r\n') if crlf else t)
