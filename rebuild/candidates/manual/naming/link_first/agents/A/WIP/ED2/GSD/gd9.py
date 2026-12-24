"""gd9.py : GetDef kit, part 9 (view4): the rows whose only wrong copy is GetDef<CThingBaseDef> (0042af3c), on the shared headers"""
import os,re,glob,subprocess
exec(open(os.environ['KEEP']+'/GSD/gd8.py').read().split('# 0071da70')[0])
def hdr(h,old,new):
    p=L+'/view4/rebuild/include/engine/%s.h'%h; s=subprocess.check_output(['git','show','HEAD:rebuild/include/engine/%s.h'%h],text=True); assert s.count(old)==1; open(p,'w').write(s.replace(old,new))
OC='#ifdef FABLE_RETAIL_%s_ONCREATE\n    // Opt-in (ED2, 2026-12-24, row 0x%s): ?OnCreate@%s@@UAEXXZ (Ego_r.pdb + FableWin.pdb), CTCBase slot 4. Declaration only, no layout change.\n    virtual void OnCreate();\n#endif\n'
hdr('CTCClock','    virtual void OnInitialActivate(); ',OC%('CTCCLOCK','007327F0','CTCClock')+'    virtual void OnInitialActivate(); ')
hdr('CTCBed','    void StartGetOutOfBedAnimation(long animation); ',OC%('CTCBED','00746860','CTCBed')+'    void StartGetOutOfBedAnimation(long animation); ')
X='#define FABLE_RETAIL_CTHING\n#define FABLE_RETAIL_CTCBASE\n#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY\n'
def top(a,layout):
    s=head(a); L_=[]
    for l in s.split('\n'):
        if not l.startswith('//'): break
        if l.startswith('// Layout:'): l='// Layout: '+layout
        if l.startswith('// Storage audit:') or l.startswith('// Grade:'): continue
        L_.append(l)
    return '\n'.join(L_)+'\n'
def oncreate(a,cls,defs,inc,body,mid=''):
    w(a,top(a,'the shared headers (engine/%s); no local class.'%', engine/'.join(inc) if not mid else 'the shared headers; engine/ has no header of CTCOverheadDisplay, so the class stays here (Ego_r.pdb member names, 4-byte retail lists).')+D+X+defs+G+I+'#include "engine/CThing.h"\n#include "engine/CTCBase.h"\n'+''.join('#include "engine/%s"\n'%h for h in inc)+mid+body)
B='''void %s::OnCreate()
{
    CDefPointer<const CThingBaseDef> thing_def;
    if (GetDefinitionManager().GetDef(ParentThing->%s, &thing_def))
        thing_def->GetSubDef(&PDef);
}
'''
oncreate('007327f0','CTCClock','#define FABLE_RETAIL_CTCCLOCK_ONCREATE\n',['CTCClock.h'],B%('CTCClock','GetDefGlobalIndex()'))
oncreate('00746860','CTCBed','#define FABLE_RETAIL_CTCBED_ONCREATE\n',['CTCBed.h'],B%('CTCBed','GetDefGlobalIndex()'))
oncreate('007b7b60','CTCOverheadDisplay','#define FABLE_RETAIL_STLP_LIST\n',[],B.replace('{\n','{\n    const CThing& parent = *ParentThing;\n',1).replace('ParentThing->%s','parent.%s')%('CTCOverheadDisplay','GetDefGlobalIndex()'),'''#include "stlport/fable_containers.h"
class COverheadDisplayDef;
class CTCOverheadDisplay : public CTCBase {
public:
    virtual void OnCreate();
private:
    std::list<std::pair<long, float> >     DamageValues;     // +0x0c
    std::list<std::pair<long, float> >     RepairValues;     // +0x10
    std::list<std::pair<long, float> >     RenownValues;     // +0x14
    CDefPointer<const COverheadDisplayDef> PDef;             // +0x18
};
''')
for a in '0076c8a0','0076c9a0':
    s=head(a); s=cut(s,'template<class T> bool CDefinitionManager::GetDef(long index','#ifdef _MSC_VER\n#pragma auto_inline(on)')
    s=s.replace('#include "fable_string.h"\n','#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY\n'+G+'#include "fable_string.h"\n',1); w(a,s)
