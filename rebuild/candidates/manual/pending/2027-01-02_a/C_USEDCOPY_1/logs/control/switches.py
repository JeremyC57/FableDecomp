"""switches.py : stlport/fable_sort.h refuses each sort or heap switch of stlport/fable_containers.h, and a file without FABLE_RETAIL_STLP_SORT_FASTCALL. By `g++ -E` (cl under Wine hangs on #error, GOTCHAS.md)."""
import os,re,subprocess; W=os.environ['W'].rstrip('/')+'/'; K=os.environ['K'].rstrip('/')+'/'
H=open(K+'st/rebuild/include/stlport/fable_sort.h').read(); S=re.findall(r'defined\((FABLE_\w+)\)',H)
def pp(*d): r=subprocess.run(['g++','-E','-P','-m32','-D_MSC_VER=1310','-U__GNUC__','-I'+K+'st/rebuild/include','-I'+W+'rebuild/include',*['-D'+x for x in d],'-x','c++','-'],input='#include "stlport/fable_sort.h"\n',capture_output=True,text=True); return [l for l in r.stderr.split('\n') if '#error' in l and 'error:' in l]
F='FABLE_RETAIL_STLP_SORT_FASTCALL'; n=0
for s in S: e=pp(F,s); g=any('holds the whole sort' in x for x in e); n+=g; print(s,'refused' if g else 'NOT REFUSED')
print(n,'of',len(S),'switches refused'); e=pp(); print('without',F+':','refused' if any('needs '+F in x for x in e) else 'NOT REFUSED'); print('with',F,'alone:','taken' if not pp(F) else pp(F)[:2])
