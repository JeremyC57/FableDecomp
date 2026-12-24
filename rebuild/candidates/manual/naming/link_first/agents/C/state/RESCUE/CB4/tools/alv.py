"""alv.py KITOUT ROW...: tries the shared containers header for a vector home of C_ALLOC_1: variants of switches; writes the first text that is SAME to in/KITOUT/src/ROW.cpp"""
import sys,os,subprocess,re
L=os.environ['L']; K='T_AV'; out=sys.argv[1]; os.makedirs(f'{L}/in/{K}/src',exist_ok=True)
DEF='#define FABLE_RETAIL_DEF_CLASS_BASE\n'
def cd(h,*d): return ''.join(f'#define FABLE_RETAIL_{x}\n' for x in d)+'@#include "engine/%s.h"\n'%h
T={'CCardPositionsDef':cd('CCardPositionsDef','DEF_CLASS_BASE'),'CCardDef':cd('CCardDef','DEF_CLASS_BASE'),'CShopItemDef':cd('CShopItemDef','DEF_CLASS_BASE','CSHOPITEMDEF'),
'CMapInfo':cd('CMapInfo','CMAPINFO_LOADBINARY'),'CRegion':cd('CRegion','CREGION','CREGION_EXTERNAL_COPY_PASS33'),'CRGBColour':cd('CRGBColour'),
'CHeroLogBook::CQuestObjectiveDesc':cd('CHeroLogBook','CHEROLOGBOOK_QUEST_DESCS'),'CDefPointer<const CHeroAbilityDef>':'#define FABLE_RETAIL_DEF_CLASS_BASE\n@class CHeroAbilityDef;\n#include "engine/CDefPointer.h"\n',
'const NHeroInformationScreens::CBase*':'@namespace NHeroInformationScreens { class CBase; }\n'}
R={'004ebca9':('CCardPositionsDef','op'),'004ebf32':('CCardDef','op'),'004e9ad3':('CShopItemDef','op'),'005f9f5a':('CDefPointer<const CHeroAbilityDef>','op'),
'004ebedb':('CCardPositionsDef','ac'),'004ec10f':('CCardDef','ac'),'004e9c63':('CShopItemDef','ac'),'00515020':('CMapInfo','acm'),'005fa10a':('CDefPointer<const CHeroAbilityDef>','io'),'0047c030':('CHeroLogBook::CQuestObjectiveDesc','io'),
'005fa3a5':('CDefPointer<const CHeroAbilityDef>','pb'),'0047c420':('CHeroLogBook::CQuestObjectiveDesc','pb'),'0066eda6':('const NHeroInformationScreens::CBase*','pb'),'00519800':('CMapInfo','rs'),
'005179c0':('CRGBColour','ct'),'0051bec0':('CRegion','ct')}
def sig(t,k):
    V=f'std::vector<{t} >'
    ct=f'{t} const' if t.endswith('*') else f'const {t}'
    return {'op':f'template {V}& {V}::operator=(const {V}&);\n','ac':f'template {t}* {V}::_M_allocate_and_copy<{ct}*>(unsigned int, {ct}*, {ct}*);\n',
 'acm':f'template {t}* {V}::_M_allocate_and_copy<{t}*>(unsigned int, {t}*, {t}*);\n','io':f'template void {V}::_M_insert_overflow({t}*, {ct}&, const std::__false_type&, unsigned int, bool);\n',
 'pb':f'template void {V}::push_back({ct}&);\n','rs':f'template void {V}::reserve(unsigned int);\n','ct':f'template {V}::vector(unsigned int);\n'}[k]
o={'s':'#pragma optimize("s", on)\n','sy':'#pragma optimize("s", on)\n#pragma optimize("y", off)\n','':''}
def sw(*a): return ''.join(f'#define FABLE_RETAIL_STLP_{x}\n' for x in a)
SW={'op':[('VECTOR','VECTOR_C','VECTOR_ALLOCATE_COPY_DECL','VECTOR_CLEAR_DECL'),('VECTOR','VECTOR_C','VECTOR_ALLOCATE_COPY_DECL','VECTOR_CLEAR_DECL','UNINIT_COPY_FORCEINLINE','DESTROY_DISPATCH_FORCEINLINE','COPY_SIZE_FORCEINLINE'),('VECTOR','VECTOR_C')],
'ac':[('VECTOR','VECTOR_C'),('VECTOR','VECTOR_C','VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22')],
'io':[(),('VECTOR','VECTOR_CLEAR_DECL')],'pb':[('VECTOR_OVERFLOW_OUTOFLINE',),()],
'rs':[('VECTOR','VECTOR_C','VECTOR_RESERVE','VECTOR_RESERVE_ALLOCATE_AND_COPY','VECTOR_ALLOCATE_COPY_DECL','VECTOR_CLEAR_DECL'),('VECTOR','VECTOR_C','VECTOR_RESERVE')],'ct':[(),('VECTOR',),('VECTOR','VECTOR_C')]}
SW['acm']=SW['ac']
W=os.environ['HT']
for r in sys.argv[2:]:
    t,k=R[r]; d,inc=T[t].split('@'); h=subprocess.run(f"git -C {W} show HEAD:$(git -C {W} ls-files 'rebuild/src/compiled/*_{r}.cpp')",shell=True,capture_output=True,text=True,errors='replace').stdout
    com=''; 
    for l in h.split('\n'):
        if l.startswith('//') or not l.strip() and not com: com+=l+'\n'
        else: break
    best='-'; done=0
    for w in SW[k]:
        for p in ('s','','sy'):
            x=com+o[p]+d+sw(*w)+'#include "stlport/fable_containers.h"\n'+inc+sig(t,k); open(f'{L}/in/{K}/src/{r}.cpp','w').write(x)
            a=subprocess.run(['bash',L+'/tools/q.sh',K,r],capture_output=True,text=True).stdout.split('\n')[0]
            print(r,k,w,p,a[:230],flush=True)
            if ' SAME ' in a: open(f'{L}/in/{out}/src/{r}.cpp','w').write(x); done=1; break
        if done: break
print('ALVDONE')
