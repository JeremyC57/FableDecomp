import os,glob
L=os.environ['L']; D=L+'/v12/hs/inc/'; H=glob.glob(L+'/v12/kt/head_*')[0]+'/rebuild/include/'
def ed(n,*r):
    t=open(H+n,encoding='latin-1',newline='').read(); crlf='\r\n' in t; t=t.replace('\r\n','\n')
    for a,b in r: assert t.count(a)==1,(n,t.count(a),a[:80]); t=t.replace(a,b)
    open(D+n,'w',encoding='latin-1',newline='').write(t.replace('\n','\r\n') if crlf else t)
ed('stlport/fable_containers.h',('''#ifdef FABLE_RETAIL_STLP_VECTOR_RANGE_CTOR
    // Retail opt-in (chunk 1018,''','''#ifdef FABLE_RETAIL_STLP_VECTOR_RANGE_CTOR_OUTOFLINE
    // Opt-in (row 0x00459AF3 CPlayerInventoryDef::CPlayerInventoryDef): the same range constructor as below, called out of line. `vector<long> v(6, 0)` takes it with two
    // ints and calls ??$?0H@?$vector@JV?$allocator@J@std@@@std@@QAE@HHABV?$allocator@J@1@@Z 0x00453659. Declaration only.
    template <class _InputIter> vector(_InputIter first,_InputIter last,const _Alloc& a=_Alloc());
#endif
#ifdef FABLE_RETAIL_STLP_VECTOR_RANGE_CTOR
    // Retail opt-in (chunk 1018,'''))
ed('engine/CHeroCombatDef.h',(''' CHeroCombatDef(const CHeroCombatDef & p0);
 CHeroCombatDef();
''','''#ifndef FABLE_RETAIL_CHEROCOMBATDEF_IMPLICIT_CTOR   // opt-in (row 0x00458AA7): both PDBs mark the default and the copy constructor compiler-generated
 CHeroCombatDef(const CHeroCombatDef & p0);
 CHeroCombatDef();
#endif
'''),(''' CHeroCombatDef & operator=(const CHeroCombatDef & p0);
''','''#ifndef FABLE_RETAIL_CHEROCOMBATDEF_IMPLICIT_ASSIGN   // opt-in (row 0x00461F7C): both PDBs mark the assignment compiler-generated
 CHeroCombatDef & operator=(const CHeroCombatDef & p0);
#endif
'''))
ed('engine/CMeleeCombatAbilityDef.h',('''    virtual unsigned long GetSizeofClass();
''','''    virtual unsigned long GetSizeofClass();
#ifdef FABLE_RETAIL_CMELEECOMBATABILITYDEF_ASSIGN_DECL
    CMeleeCombatAbilityDef& operator=(const CMeleeCombatAbilityDef& other);   // opt-in (row 0x0046244C): 0x00462451, called out of line. Declaration only.
#endif
'''))
ed('engine/CCombatAbilityBlockingData.h',(''' CCombatAbilityBlockingData(const CCombatAbilityBlockingData&);
#ifdef''','''#ifndef FABLE_RETAIL_CCOMBATABILITYBLOCKINGDATA_IMPLICIT_COPY   // opt-in (row 0x00739760): both PDBs mark the copy constructor compiler-generated
 CCombatAbilityBlockingData(const CCombatAbilityBlockingData&);
#endif
#ifdef'''))
# engine/CCombatAbilityBlockDefBase.h is edited by hand in inc/ (opt-in _CTOR; the assertion pinned to line 14)
