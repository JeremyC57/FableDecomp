"""dt3hand.py: copy constructors and destructors of DEF classes without an Alloc row, on the shared headers -> in/C_DEFTAB_3/src"""
import re,glob,os
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'; O=L+'in/C_DEFTAB_3/src/'
PD={}
for f,n in (('egor_pdb_names.tsv','Ego_r.pdb'),('fablewin_pdb_names.tsv','FableWin.pdb')):
    for l in open('ghidra_out/'+f,errors='replace'):
        q=l.rstrip('\n').split('\t')
        if q[-1][:3] in ('??0','??1'): PD.setdefault(q[-1],{})[n]=q[0]
def ev(s):
    d=PD.get(s,{}); return ' and '.join(k+' 0x'+v.upper().zfill(8) for k,v in d.items())+('' if len(d)>1 else ' (one PDB)') if d else 'NOPDB'
def put(r,title,leaf,tab,body,defs,inc,note):
    h=open(glob.glob(f'rebuild/src/compiled/*/*/*_{r}.cpp')[0]).read(); b=re.search(r'(?:length |, )(\d+) bytes',h)
    t='\n'.join([title,'// Leaf: '+leaf,f'// Retail: Fable.exe (TLC, VC7.1) @ 0x{r.upper()}, {b.group(1) if b else "?"} bytes.','// Name: '+ev(leaf)+f'. Class table 0x{tab.upper()}.']+note)+'\n'
    t+=''.join('#define '+d+'\n' for d in defs)+''.join(f'#include "{i}"\n' for i in inc)+'#pragma optimize("s", on)\n\n'+body
    open(O+r+'.cpp','w').write(t); print(r,ev(leaf),b and b.group(1))
N1='// Class: engine/%s.h with the members and the virtual functions of the PDB class record, so the table this unit writes has all 25 slots of Fable.exe.'
N2='// Shape: the definition modules are compiled for size; the pragma stands behind the includes, so that inline functions of the headers keep the command line\'s setting.'
IM='// The constructor is the compiler\'s own; a function of this file, never called, makes the compiler write it here.'
def cp(r,c,tab,decl=None,mem=None,extra=()):
    leaf=f'??0{c}@@QAE@ABV0@@Z'; T=f'// {c}::{c}(const {c}& other) -- copy constructor: the base definition, the class table, then every member'
    if decl: body=f'{c}::{c}(const {c}& other)\n    : CParentDefClassBase(other)\n'+''.join(f'    , {m}(other.{m})\n' for m in mem)+'{\n}\n'; note=[N1%c,N2]
    else: body=f'namespace {{\n// Fidelity: scaffolding, not retail. Never called.\n#pragma inline_depth(0)\nvoid ReferenceConstructor({c}* object, const {c}& other) {{ object->{c}::{c}(other); }}\n#pragma inline_depth()\n}}\n'; note=[N1%c,IM,N2]
    put(r,T,leaf,tab,body,['FABLE_RETAIL_DEF_CLASS_BASE',*extra]+([decl] if decl else []),[f'engine/{c}.h'],note)
cp('0046ee2d','CQuickAccessItemButtonGuiDef','012360a4','FABLE_RETAIL_CQUICKACCESSITEMBUTTONGUIDEF_COPY_CTOR_DECL',['ButtonGraphic','Position','Offset'])
cp('004787f6','CAbilityTrackLevelDef','01236504','FABLE_RETAIL_CABILITYTRACKLEVELDEF_COPY_CTOR_DECL',['ExperienceCost','AbilityUnlocked','Description'],['FABLE_RETAIL_CABILITYTRACKLEVELDEF_VIRTUALS'])
cp('0046f1b4','CAbilityButtonGuiDef','0123610c'); cp('0046f6dc','CLensFlareElementDef','01236174'); cp('0047318d','CEnvironmentThemeDef','01236244'); cp('004784b3','CAppearanceModifierScalingDef','01236434')
