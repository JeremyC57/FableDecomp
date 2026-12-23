p='LANEROOT/p9_b4/w2/rebuild/include/stlport/fable_containers.h'; b=open(p,newline='',encoding='utf-8').read(); nl='\r\n' if '\r\n' in b else '\n'
def R(old,new):
    global b; old=old.replace('\n',nl); new=new.replace('\n',nl); assert b.count(old)==1,old; b=b.replace(old,new)
R('''#ifdef FABLE_RETAIL_GAMEOBJECT_VECTOR_POD_GROW
class CThingGameObject;
#endif
''','''#ifdef FABLE_RETAIL_GAMEOBJECT_VECTOR_POD_GROW
class CThingGameObject;
#endif
#ifdef FABLE_RETAIL_STLP_VECTOR_STRING_OVERFLOW_DECL
class CCharString;
#endif
''')
L=[l for l in b.split(nl) if l.startswith('template<> void vector<pair<CCharString,CCharString> >::_M_clear();')]; assert len(L)==1
i=b.index(L[0]); j=b.index(nl+'#endif',i)+len(nl+'#endif'); assert j-i<400
new='''
#ifdef FABLE_RETAIL_STLP_VECTOR_STRING_OVERFLOW_DECL
// Per-TU opt-in (row 0x005F6E40 CTCInventoryAbilities::OnSerialise, a size-mode TU that grows a vector<CCharString> and a vector<EHeroAbility>):
// vector<CCharString>::_M_insert_overflow 0x00433530, declared only. Retail kept another TU's copy, which has a frame pointer; that of
// vector<EHeroAbility> 0x005F9495 has none.
template<> void vector<CCharString>::_M_insert_overflow(iterator,const CCharString&,const __false_type&,size_type,bool);
#endif'''.replace('\n',nl)
b=b[:j]+new+b[j:]
open(p,'w',newline='',encoding='utf-8').write(b)
