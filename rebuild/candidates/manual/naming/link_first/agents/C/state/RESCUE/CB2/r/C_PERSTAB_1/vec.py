import re,glob
S='/tmp/claude-0/s/912842151751/scratchpad/'; R=S+'lanes/CB2/r/C_PERSTAB_1/'; W=S+'wt_cb2_g/rebuild/src/compiled/'
src=lambda a: open(glob.glob(W+'*/*/*_%s.cpp'%a)[0]).read()
def com(a):
    out=[]
    for x in src(a).split('\n'):
        if x.startswith('//'): out.append(x)
        elif x.strip(): break
    return out
P=['FABLE_RETAIL_CPERSISTCONTEXT','FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERVECTOR_NAMED_BODY']
INV=['FABLE_RETAIL_CCHARSTRING','FABLE_RETAIL_CWIDESTRING','FABLE_RETAIL_CCLASS','FABLE_RETAIL_DEF_CLASS_BASE','FABLE_RETAIL_CTCBASE','FABLE_RETAIL_CTHINGPHYSICAL','FABLE_RETAIL_CTHINGGAMEOBJECT','FABLE_RETAIL_CREGION','FABLE_RETAIL_CTCINVENTORYMAP_REGIONINFO_CTOR']
def vec(a,T,D,I,spec=''):
    c=com(a); s='??$TransferVector@V%s@@@CPersistContext@@QAEXPBDAAV?$vector@V%s@@V?$allocator@V%s@@@std@@@std@@@Z'
    if '::' in T:
        o,n=T.split('::'); m='%s@%s'%(n,o); c=['// Leaf: '+s%(m,m,m) if x=='// Leaf: Transfer' else x for x in c]; c[0]=c[0].replace('CPersistContext::Transfer<%s>'%n,'CPersistContext::TransferVector<%s>'%T).replace('std::vector<%s>'%n,'std::vector<%s>'%T)
    t='\n'.join(c)+'\n'+''.join('#define %s\n'%x for x in D)+''.join('#include "%s"\n'%x for x in I)+'\n'+spec+'template void CPersistContext::TransferVector<%s>(const char* name, std::vector<%s>& value);\n'%(T,T)
    open(R+'e/%s.cpp'%a,'w').write(t)
vec('0074de50','CDefIndex',P,['rebuild_abi.h','stlport/fable_containers.h','engine/CDefIndex.h','engine/CPersistContext.h'],'template <> void std::vector<CDefIndex, std::allocator<CDefIndex> >::clear();   // 0x0074D5D0: out of line in this module (declared, not defined)\n')
vec('00cdcf80','bool',P,['stlport/fable_containers.h','engine/CPersistContext.h'],'template <> bool* std::vector<bool, std::allocator<bool> >::erase(bool* first, bool* last);   // 0x004676BB: out of line (declared, not defined)\n')
for a,n,e in(('00619710','CUIMiniMapMarker','0x00616D50'),('006197d0','CUIRegionInfo','0x00616DA0')):
    T='CTCInventoryMap::'+n
    vec(a,T,INV+P,['fable_string.h','stlport/fable_containers.h','engine/CPersistContext.h','engine/CTCInventoryMap.h'],'template <> %s* std::vector<%s, std::allocator<%s> >::erase(%s* first, %s* last);   // %s: out of line (declared, not defined)\n'%(T,T,T,T,T,e))
# Transfer<COpinionTransientOffset>
c=com('00685f80'); c=['// Leaf: ??$Transfer@VCOpinionTransientOffset@@@CPersistContext@@QAEXPBDAAVCOpinionTransientOffset@@ABV1@@Z' if x=='// Leaf: Transfer' else x for x in c]
b=src('00685f80'); b=b[b.index('template <class T>\nvoid CPersistContext::Transfer('):]
b=re.sub(r'case (\d):',lambda m:'case MODE_%s:'%['LOAD_TEXT','SAVE_TEXT','LOAD_BINARY','SAVE_BINARY','CLEAR'][int(m[1])],b)
D=['FABLE_RETAIL_CCHARSTRING','FABLE_RETAIL_CTCBASE','FABLE_RETAIL_DEF_CLASS_BASE','FABLE_RETAIL_CTCCREATUREOPINIONOFHERO','FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_SERIALISE','FABLE_RETAIL_CDATAOUTPUTSTREAM','FABLE_RETAIL_CPERSISTCONTEXT','FABLE_RETAIL_COPINIONTRANSIENTOFFSET_BINARY']
open(R+'e/00685f80.cpp','w').write('\n'.join(c)+'\n'+''.join('#define %s\n'%x for x in D)+'#include "fable_string.h"\n#include "stlport/fable_containers.h"\n#include "engine/CDataOutputStream.h"\n#include "engine/CPersistContext.h"\n#include "engine/CPersistContext_TransferableComponent.h"\n#include "engine/CTCCreatureOpinionOfHero.h"\n\n'+b)
