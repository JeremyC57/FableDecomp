"""E4_CALLS_2, part 5: CBasicString<char>::Compare 0x00411570 through the shared string header instead of a free `Compare` in the row"""
# 00dcdf60 00e3ac70 00f058d0: equal only with a noinline Compare, and then their copy of ??8?$CBasicString@D@@QBE_NPBD@Z has 20 bytes, not the 88 of its home 0x004115A0: left out
import os,sys,re; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
C='CBASICSTRING_COMPARE_BODY CCHARSTRING_SAVE_SECTION_COMPARE '
V={'00d91320':'CBASICSTRING_COMPARE_BODY BEARDY_ORIGINAL_TEXT_COMPARISON_PASS27 CBASICSTRING_TEXT_EQ_COMPARE_ZERO','00dcdf60':None,'00e3ac70':None,'00f058d0':None,
 '0076df90':C+'CCHARSTRING_SUBSTRING CCHARSTRING_GETASLOWERCASE CCHARSTRING_FORCEINLINE_EQ','004b9250':C,'0089ad90':'CCHARSTRING_FORCEINLINE_EQ','0076e2f0':'CCHARSTRING_FORCEINLINE_EQ','00f1a990':'CBASICSTRING_COMPARE_BODY BEARDY_ORIGINAL_TEXT_COMPARISON_PASS27 CBASICSTRING_TEXT_EQ_COMPARE_ZERO'}
F='extern "C" void __cdecl free(void* p);                  // 0x00BFEA14\n'
R=(sys.argv[1:] or [a for a in V if V[a] is not None])
for a in R:
    fresh(a); t,n=rd(path(a)); i=re.search(r'^(#pragma auto_inline\(off\)|(inline )?long __fastcall Compare\(|class CCharStringData \{)',t,re.M).start(); j=re.compile(r'^class CCharString \{.*?^\};\n',re.S|re.M).search(t,i).end()
    mid=t[i:j]; k='namespace NScript { class CPredicateBase; }\n'; o=''.join('#define FABLE_RETAIL_%s\n'%x for x in ['CCHARSTRING']+V[a].split())
    t=t[:i]+(k if k in mid else '')+o+'#include "fable_string.h"\n'+t[j:]
    if a=='0076df90': t=t.replace('.GetString()','.GetAsCharArray()'); t=re.sub(r'^CCharString __fastcall operator\+\(.*\n','',t,flags=re.M)
    if a=='0076e2f0': q=t.index('FABLE_FORCEINLINE bool operator==(const CCharString& a'); t=t[:q]+t[t.index('}\n',q)+2:]
    wr(path(a),t,n)
