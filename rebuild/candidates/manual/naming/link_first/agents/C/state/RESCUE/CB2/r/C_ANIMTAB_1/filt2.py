exec(open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_ANIMTAB_1/filt.py').read().split("two('00752640'")[0])
t=src('008619c0'); t=cut(cut(t,'CAnimFilterBase'),'CAnimFilterAnyGroup'); put('008619c0',rep(rep(t,'CAnimFilterBase',ANY),'CAnimFilterAnyGroup',''))
t=src('0073e1d0'); i=t.index('// Leaf'); h=t[:t.index('#include')]
h=h.replace('// public: virtual long __thiscall CAnimFilterOf3Groups::Accepts(class CAnimationEntry const *)\n','').replace('// Leaf: ?Accepts@CAnimFilterOf3Groups@@UAEJPBVCAnimationEntry@@@Z','// Leaf: ??RCAnimFilterOf3Groups@@UBE_NABVCAnimationEntry@@@Z').replace('CAnimFilterOf3Groups::Accepts(const CAnimationEntry*)','CAnimFilterOf3Groups::operator()(const CAnimationEntry& entry) const')
h=h.replace('// No shared CAnimFilterOf3Groups, CAnimationEntry, CCharString or CDefString header exists.\n','')
D='''#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_TRANSFER
#define FABLE_RETAIL_CDEFINITIONMANAGER_LOADBINARY_PASS29
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#include <string.h>
#include "stlport/fable_containers.h"
#include "engine/CAnimationEntry.h"
#include "engine/CAnimFilterOf3Groups.h"

bool CAnimFilterOf3Groups::operator()(const CAnimationEntry& entry) const
{
    return !strcmp(GDefStringTable.GetStringAsCharArray(entry.GroupName.TablePos), Group1.GetAsCharArray()) ||
           !strcmp(GDefStringTable.GetStringAsCharArray(entry.GroupName.TablePos), Group2.GetAsCharArray()) ||
           !strcmp(GDefStringTable.GetStringAsCharArray(entry.GroupName.TablePos), Group3.GetAsCharArray());
}
'''
put('0073e1d0',h+D)
t=src('0073e190'); h='\n'.join(l for l in t.split('\n') if l.startswith('//'))
print(h[:900]); print(src('005e35f0')[:10])
