"""tests.py : (tree root, after edit.py's sources) as EVENT_LISTS_1/tests.py, for the list of the banks; the tests of the class see all of it (libpk/CSoundSystemOwner.h)"""
import os,re
s=open(os.path.dirname(os.path.abspath(__file__))+'/../EVENT_LISTS_1/tests.py').read(); i=s.index("for a,t in O.items(): open("); BS={'00c09e40','00c09e50','00c09e60','00c09ea0','00c09ec0','00c09ed0','00c09ee0','00c09ef0','00c09f00','00c098d0','00c09f10'}
s=s[:i]+'''for a in O:
    if a not in BS: O[a]=re.sub(r'(#include "../src/compiled/[^"]*"\\n)',lambda m:m[1]+'#define FABLE_RETAIL_BANK_CLASS\\n#include "libpk/CStreamSoundBank.h"\\n#include "libpk/CSoundSystemOwner.h"\\n',O[a],count=1)
'''+s[i:]
u='.replace("AA=os.path.dirname(os.path.abspath(__file__));","AA=EE;")'; assert s.count(u)==1
s=s.replace(u,u+'''.replace("a.startswith('00c15')","a.startswith('00c09')").replace("X='CSoundAtmosChannel' if 'VCSoundAtmosChannel@@' in s else 'CSoundAtmos'","X='CStreamSoundBank'")''')
exec(compile(s,'tests','exec'))
