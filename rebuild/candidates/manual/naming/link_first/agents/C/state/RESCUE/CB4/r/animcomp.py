import glob,re,os
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'; O=L+'in/O_ANIMCOMP/src/'; os.makedirs(O,exist_ok=True)
D=['FABLE_RETAIL_DEF_CLASS_BASE','FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR','FABLE_RETAIL_CCHARSTRING','FABLE_RETAIL_CDEFSTRINGTABLE','FABLE_RETAIL_ANIMCOMPONENT']
P=['FABLE_RETAIL_CIVCOUNTEDPOINTER','FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN','FABLE_RETAIL_CANIMATIONENTRY_ADD_COMPONENT']
def cut(r,body,defs,inc,sub=()):
    f=glob.glob(f'rebuild/src/compiled/*/*/*_{r}.cpp')[0]; t=open(f).read().replace('\r\n','\n')
    head=t[:re.search(r'(?m)^(#|class |struct |namespace )',t).start()]
    for a,b in sub: assert a in head,(r,a); head=head.replace(a,b)
    open(O+r+'.cpp','w').write(head+''.join(f'#define {d}\n' for d in defs)+''.join(f'#include "{i}"\n' for i in inc)+'\n'+t[t.index("\n"+body)+1:].rstrip()+'\n'); print(r)
def a(r,c,body=None): cut(r,body or f'CAnimComponentBase* {c}::Alloc',D,['fable_string.h','engine/CDefString.h',f'engine/{c}.h'])
a('005dfe90','CAnimComponentFlags'); a('005df930','CAnimComponentStrikeResponseAnim'); a('005df690','CAnimComponentCombatHandedness'); a('005df890','CAnimComponentFollowingOnAnimFilter'); a('005df7f0','CAnimComponentFollowingOnAnim'); a('005df750','CAnimComponentCombatMisc')
a('005e0030','CAnimComponentStrikeResponseAnim',"// VC7.1 emits a class's vtable")
E_=['engine/CAnimationEntry.h','engine/CAnimComponentTransitionInTime.h']
cut('005dec70','CAnimationEntry::CAnimationEntry(',D+P+['FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN_FORCEINLINE','FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_FORCEINLINE','FABLE_RETAIL_CANIMATIONENTRY_SEAT_ASSIGN_PASS27','FABLE_RETAIL_CANIMATIONENTRY_ASSIGN_SIZE_BODY','FABLE_RETAIL_CANIMATIONENTRY_TRANSITION_CTOR'],E_)
cut('005ded00','CAnimationEntry::CAnimationEntry(',D+P,E_+['engine/CAnimComponentFlags.h','engine/CAnimComponentDelayTime.h'])
S_='FABLE_RETAIL_CANIMCOMPONENT%s_CTOR_DECL'
for r,c,w in(('005df6b0','CAnimComponentCombatComboChain','COMBATCOMBOCHAIN'),('005df900','CAnimComponentStrikeResponseAnim','STRIKERESPONSEANIM')):
    cut(r,f'{c}::{c}(',D+[S_%w],['fable_string.h','engine/CDefString.h',f'engine/{c}.h'])
cut('005ded00','CAnimationEntry::CAnimationEntry(',D+P+['FABLE_RETAIL_CANIMATIONENTRY_VALUES_CTOR'],E_+['engine/CAnimComponentFlags.h','engine/CAnimComponentDelayTime.h'])
