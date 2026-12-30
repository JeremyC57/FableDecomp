from hx import *
# 30 Dec 05:46 rule: new full specialisations of shared classes go on the shared headers too
def Z(a,*subs):
    if a in LEFT: return
    t=text(ST+src(a)).replace('\r\n','\n')
    for o,n in subs: t,k=re.subn(o,lambda m:n,t,count=1,flags=re.S); assert k,(a,o[:70])
    put(a,t)
Z('006a3f80',(r'namespace std \{ template <class T0, class T1> struct pair; \}\ntemplate <class T0> class CIntelligentPointer;.*?void __fastcall sort\([^\n]*\n',d('CINTELLIGENTPOINTER CINTELLIGENTPOINTER_COPY CINTELLIGENTPOINTER_ASSIGN STLP_SORT_FASTCALL')+i('CIntelligentPointer CVectorMap')+'class CThing;\n'),
  (r'std::sort<[^\n]*','''typedef CKeyPairCompareLess<long, CIntelligentPointer<CThing> > CCompare;
    std::sort((std::pair<long, CIntelligentPointer<CThing> >*)self->f0, (std::pair<long, CIntelligentPointer<CThing> >*)self->f4, *(CCompare*)&self->f0c);'''))
Z('005e3d50',(r'namespace std \{ template <class T0, class T1> struct pair; \}\nclass CAnimationEntry;.*?void __fastcall sort\([^\n]*\n',d('CDEFSTRINGTABLE CCHARSTRING ANIMCOMPONENT DEF_CLASS_BASE CIVCOUNTEDPOINTER STLP_SORT_FASTCALL')+i('CAnimationEntry CVectorMap')),
  (r'std::sort<[^\n]*','''typedef CKeyPairCompareLess<unsigned long, CAnimationEntry> CCompare;
    std::sort((std::pair<unsigned long, CAnimationEntry>*)self->target, (std::pair<unsigned long, CAnimationEntry>*)self->arg2, *(CCompare*)&self->value);'''))
T('006baf40',d('STLP_FINAL_INSERTION_SORT_BODY')+i('CCountedPointer stlport/fable_containers.h CVectorMap')+'''class CFaction;
template void __fastcall std::__final_insertion_sort(std::pair<unsigned long, CCountedPointer<CFaction> >*, std::pair<unsigned long, CCountedPointer<CFaction> >*, CKeyPairCompareLess<unsigned long, CCountedPointer<CFaction> >);
''')
T('0065fefc',SZ+d('CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY STLP_LIST')+i('CCountedPointer stlport/fable_containers.h')+'''class CVillageTaskSecuritySweep;
template void std::_List_base<CCountedPointer<CVillageTaskSecuritySweep>, std::allocator<CCountedPointer<CVillageTaskSecuritySweep> > >::clear();
''')
AM=d('STLP_TREE_INC_OUTOFLINE STLP_RB_INCREMENT_SIZE_OWNER_PASS27 STLP_MAP')+i('stlport/fable_map.h')
Z('00979910',(r'struct CAttackerNode \{.*?\n(?=struct CCombatantInfo \{)',AM+'typedef std::map<unsigned __int64, CThingCreatureBase*> CAttackerMap;             // operator++ of its iterator: 0x006EF790\n'),(r'for \(CAttackerIterator it','for (CAttackerMap::const_iterator it'))
Z('008e7040',(r'struct SAttackerNode \{.*?\n(?=struct CCombatantInfo \{)',AM+SZ.replace('"s"','"t"')+NF.replace('off','on')+'typedef std::map<unsigned __int64, CThingCreatureBase*> CAttackerMap;             // operator++ of its iterator: 0x006EF790\n'),(r'for \(CAttackerIterator it','for (CAttackerMap::const_iterator it'))
# the traits of shared classes: engine/CPersistTraits.h has CCharString and bool under one landed switch
