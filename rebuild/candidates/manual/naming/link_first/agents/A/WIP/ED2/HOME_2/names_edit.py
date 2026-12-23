"""names_edit.py [ROW...] : the eight home rows whose text calls a made-up name: comment lines kept (made-up names in them replaced), body rewritten on the shared headers with the class's own inline or implicit form."""
import glob,re,subprocess,sys
SC="// Inline-budget: scaffolding, not retail: makes this object emit the constructor above as the pick-any copy its callers have. Internal to this TU; never called.\n"
def D(*n): return ''.join('#define %s\n'%x for x in n)
def ref(c,copy=False):
    if copy: return "\nnamespace {\n"+SC+"void* ReferenceCopyConstructor(const %s& other)\n{\n#pragma inline_depth(0)\n    void* copy = new %s(other);\n#pragma inline_depth()\n    return copy;\n}\n}\n"%(c,c)
    return "\nnamespace {\n"+SC+"#pragma inline_depth(0)\nvoid* ReferenceConstructor() { return new %s(); }\n#pragma inline_depth()\n}\n"%c
ACT=('FABLE_RETAIL_BASE_OBJECT','FABLE_RETAIL_CCREATUREACTIONBASE','FABLE_RETAIL_CINTELLIGENTPOINTER','FABLE_RETAIL_CCHARSTRING')
COMB=('FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY','FABLE_RETAIL_STLP_MAP_COPY_OUTOFLINE','FABLE_RETAIL_C3DVECTOR','FABLE_RETAIL_C3DVECTOR_PACKED','FABLE_RETAIL_CINTELLIGENTPOINTER','FABLE_RETAIL_CINTELLIGENTPOINTER_COPY','FABLE_RETAIL_DEF_CLASS_BASE','FABLE_RETAIL_CCHARSTRING','FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG')
B={
'00485400':D('FABLE_RETAIL_CDATAINPUTSTREAM','FABLE_RETAIL_CMEMORYDATAINPUTSTREAM')+'#include "engine/CMemoryDataInputStream.h"\n'+ref('CMemoryDataInputStream'),
'0050b420':D('FABLE_RETAIL_CCHARSTRING','FABLE_RETAIL_CWIDESTRING','FABLE_RETAIL_DEF_CLASS_BASE','FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS','FABLE_RETAIL_WAD_ADD_FILE_PASS24','FABLE_RETAIL_WORLD_LEVEL_WAD_PASS33','FABLE_RETAIL_CBANKFILEASYNC_DATA')+'#include "fable_string.h"\n#include "engine/CWADBank.h"\n'+ref('CWADBank'),
'00579c35':'#pragma optimize("s", on)\n'+D('FABLE_RETAIL_COMPONENT_LIST_COPY_RANGE_PASS33','FABLE_RETAIL_SEXPSPENDUNDO_ONLY')+'#include "engine/CTCInventoryExperience.h"\n'+ref('SExpSpendUndo',True),
'006f46d0':D(*COMB)+'#include "engine/CDefendingCombatantInfo.h"\n'+ref('CDefendingCombatantInfo',True),
'006f4990':D(*COMB)+'#include "engine/CCombatantInfo.h"\n'+ref('CCombatantInfo',True),
'006f5610':D(*ACT)+D('FABLE_RETAIL_CCREATUREACTION_STRAFEFORWARD_PROTOTYPE','FABLE_RETAIL_CCREATUREACTION_SCREAMERADVANCE_PROTOTYPE')+'#include "engine/CCreatureAction_ScreamerAdvance.h"\n'+ref('CCreatureAction_ScreamerAdvance'),
'006f5650':D(*ACT)+D('FABLE_RETAIL_CCREATUREACTION_STRAFEBACKWARD_PROTOTYPE','FABLE_RETAIL_CCREATUREACTION_SCREAMERBACKOFF_PROTOTYPE')+'#include "engine/CCreatureAction_ScreamerBackOff.h"\n'+ref('CCreatureAction_ScreamerBackOff'),
'006f5ac0':D(*ACT)+D('FABLE_RETAIL_CCREATUREACTION_GENERICFIREPROJECTILEWEAPON_PROTOTYPE','FABLE_RETAIL_CCREATUREACTION_GENERICFIREPROJECTILEWEAPON_PROTOTYPE_FINISHACTION')+'#include "engine/CCreatureAction_GenericFireProjectileWeapon.h"\n\nclass CCreatureAction_HobbeSpellcasterFire : public CCreatureAction_GenericFireProjectileWeapon {\npublic:\n    CCreatureAction_HobbeSpellcasterFire() { }\n};\n'+ref('CCreatureAction_HobbeSpellcasterFire'),
}
for a in sys.argv[1:] or sorted(B):
    p=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; t=subprocess.run(['git','show','HEAD:'+p],capture_output=True).stdout.decode('latin-1').replace('\r\n','\n')
    c=re.match(r'(?://[^\n]*\n)+',t)[0]; N={'00485400':('CBase_00993b20','CDataInputStream'),'0050b420':('CBase_009d5f80','CBankFileAsync'),'006f5610':('C3DAnimFileHelpersChunk','CCreatureAction_StrafeForward'),'006f5650':('C3DAnimFileHelpersChunk','CCreatureAction_StrafeBackward'),'006f5ac0':('C3DAnimFileHelpersChunk','CCreatureAction_GenericFireProjectileWeapon')}
    if a in N: c=c.replace(*N[a])
    H='// The class comes from its shared header; %s\n'
    M={'00485400':(r'// through rtti-vtables.*?One of 10 bodies\.\n','// through rtti-vtables.tsv), then the dword member StreamSource at +0x18 is zeroed.\n'+H%'the constructor is its inline body.'),
       '0050b420':(r'$',H%'the constructor is the compiler-generated one (Ego_r.pdb and FableWin.pdb flag it so).'),'00579c35':(r'$',H%'the constructor is the compiler-generated one (Ego_r.pdb and FableWin.pdb flag it so).'),
       '006f46d0':(r'$',H%'the constructor is the compiler-generated one (Ego_r.pdb and FableWin.pdb flag it so).'),'006f4990':(r' No engine header exists for CCombatantInfo \(local model\)\.\n','\n'+H%'the constructor is the compiler-generated one (Ego_r.pdb and FableWin.pdb flag it so).'),
       '006f5610':(r'$',H%'the constructor is its inline body.'),'006f5650':(r'$',H%'the constructor is its inline body.'),'006f5ac0':(r'$','// The base class comes from its shared header; this class has none yet.\n')}
    c,n=re.subn(M[a][0].replace('$',r'\Z'),lambda m:M[a][1],c,count=1,flags=re.S); assert n==1,a
    open(p,'wb').write((c+B[a]).encode('latin-1')); print(p)
