"""ownhdr.py: the kit's new header switches, laid on HEAD's text -> t/own (then hdrmin.py w/C_ONE_08 t/own). H(header path under include, anchor text of one line, block, after=True, n=which)"""
import os,shutil
W=os.environ['W']+'/rebuild/include/'; O='t/own/rebuild/include/'; shutil.rmtree(O,ignore_errors=True); os.makedirs(O)
def H(h,anchor,block,after=True,n=0,count=1):
    if '/' not in h: h='engine/'+h
    p=O+h if os.path.exists(O+h) else W+h; t=open(p,encoding='latin1',newline='').read(); nl='\r\n' if '\r\n' in t else '\n'
    L=t.split(nl); I=[i for i,l in enumerate(L) if anchor in l]; assert len(I)==count,(h,anchor,I); i=I[n]+(1 if after else 0)
    L[i:i]=block.strip('\n').split('\n'); os.makedirs(os.path.dirname(O+h),exist_ok=True); open(O+h,'w',encoding='latin1',newline='').write(nl.join(L))
H('NInventory_CTCInventoryBase.h','#ifdef FABLE_RETAIL_NINVENTORY_CITEM_ONKILL','''
#ifdef FABLE_RETAIL_NINVENTORY_CITEM_QUESTPERSISTENT_ONE
    void SetQuestPersistentFlag(bool flag);             // opt-in (row 0x005BC7A6): both PDBs, 0x005BC6F9. Declaration only.
    bool IsQuestPersistent() const;                     // opt-in (row 0x005BF97D): both PDBs, 0x005BC729. Declaration only.
#endif
''',after=False)
H('CCategory.h','#ifdef FABLE_RETAIL_CCATEGORY_ITEMSOFTYPE','''
#ifdef FABLE_RETAIL_CCATEGORY_GETALLNONEMPTYINVENTORYITEMSINCATEGORY_ONE
public:
 void GetAllNonEmptyInventoryItemsInCategory(std::vector<CItem>& items, bool includeAll) const;   // opt-in (rows 0x005BF97D, 0x005BFA44): both PDBs, 0x005BF97D. Declaration only.
#endif
''',after=False)
H('CAnimationEntry.h',' void GetRotationInAnimation(float& rotation) const;','''
#endif
#ifdef FABLE_RETAIL_CANIMATIONENTRY_GETROTATIONBETWEENTIMES_ONE
    void GetRotationInAnimationBetweenTimes(float startTime, float endTime, float& rotation) const;   // opt-in (row 0x005DC000): both PDBs. Declaration only.
''')
H('CDisplayViewManager.h','class CDisplayViewManager {','''
#ifdef FABLE_RETAIL_CDISPLAYVIEWMANAGER_CTOR_ONE
public:
    CDisplayViewManager();                                   // opt-in (row 0x00640040): both PDBs, 0x00640040. Declaration only.
#endif
''')
H('CInputProcessZTarget.h','    long DeactivateHoldTimer;','''
#ifdef FABLE_RETAIL_CINPUTPROCESSZTARGET_DEACTIVATEZTARGET_ONE
private:
    void DeactivateZTarget(CProcessedInput& processed_input);       // opt-in (row 0x00688C40): both PDBs, private. Declaration only.
public:
#endif
''',after=False)
H('CThingCreatureBase.h','#ifdef FABLE_RETAIL_CTHINGCREATUREBASE_GETDEFHOVERSPEEDS','''
#ifdef FABLE_RETAIL_CTHINGCREATUREBASE_GETDAMAGEMELEEUNARMED_ONE
public:
    float GetDamageMeleeUnarmed() const;                             // opt-in (row 0x00662190): both PDBs, 0x00662190. Declaration only.
#endif
''',after=False)
H('CTCVillage.h','#ifdef FABLE_RETAIL_CTCVILLAGE_YELLFORHELP','''
#ifdef FABLE_RETAIL_CTCVILLAGE_SETSTANCETOHERO_ONE
public:
    void SetStanceToHero(EVillageStanceToHero stance);       // opt-in (row 0x0065BFBC): both PDBs, 0x0065BFBC. Declaration only.
#endif
''',after=False)
H('CEnvironmentSpellEffectInterpolator.h','#ifdef FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERPOLATOR_SCRIPTFORWARDS','''
#ifdef FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERPOLATOR_CANCELRADIALBLURFADE_ONE
    void CancelRadialBlurFade();                                         // opt-in (rows 0x006B8300, 0x00890180): both PDBs, 0x006B8300. Declaration only.
#endif
''',after=False)
H('NScreenEffect_CScreenEffectPriorityStack.h',' void* InsertRadialBlurEntry(float,','''
#ifdef FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_RADIALBLURPARAMS_ONE
 // Opt-in (rows 0x006B8350, 0x00880F60, 0x00881010, 0x008810C0, 0x00881150, 0x008811D0): both PDBs, the handle is the entry. Declarations only.
 CEnvironmentSpellEffectInterface::CRadialBlurParams GetRadialBlurParam(void* key) const;          // 0x00880F60
 void SetAreaCenter(void* key, const C3DVector& center);                                           // 0x00881010
 void SetBlurCenter(void* key, const C3DVector& center);                                           // 0x008810C0
 void SetAreaTrackPos(void* key, ENVIRONMENT_RADIAL_BLUR_TRACK_POSITION track);                    // 0x00881150
 void SetBlurTrackPos(void* key, ENVIRONMENT_RADIAL_BLUR_TRACK_POSITION track);                    // 0x008811D0
#endif
''',after=False)
H('CTCBuyableHouse.h','    CDefPointeeBase* PDef_Object; ','''
#ifdef FABLE_RETAIL_CTCBUYABLEHOUSE_HASMULTIPLEDRESSLEVELS_ONE
    bool HasMultipleDressLevels() const;                     // opt-in (row 0x006BF7F0): both PDBs, 0x006BF7F0. Declaration only.
#endif
''',after=False)
H('CTCHeroOpinionDeedLog.h','#ifdef FABLE_RETAIL_DEED_FRAME_PASS29','''
#ifdef FABLE_RETAIL_CTCHEROOPINIONDEEDLOG_REMOVEDEEDSTILLSEARCHINGFORWITNESSES_ONE
    void RemoveDeedStillSearchingForWitnesses(long handle);              // opt-in (row 0x006C6010): both PDBs, 0x006C5920. Declaration only.
#endif
''',after=False)
H('CTCBerserk.h','public:void PlayHitEffectAtPos(const C3DVector& pos)const;','''
#ifdef FABLE_RETAIL_CTCBERSERK_DAMAGE_DECAPITATE_ONE
    // Opt-in (rows 0x0078BE50, 0x0078BFC0): both PDBs. Declarations only.
    float GetBerserkDamageToEnemyMultiplier() const;                     // 0x0078BE50
    bool ShouldAttackDecapitate() const;                                 // 0x0078BFC0
#endif
''')
H('CThingCreatureBase.h','#ifdef FABLE_RETAIL_CTHINGCREATUREBASE_FLAT_GETPROPERTY','''
#ifdef FABLE_RETAIL_CTHINGCREATUREBASE_FLAT_GETDAMAGEMELEEUNARMED_ONE
    float GetDamageMeleeUnarmed() const;                                 // opt-in (row 0x00838BC0), the flattened view: both PDBs, 0x00662190. Declaration only.
#endif
''',after=False)
H('CMeshBankStateBlock.h','        TBoneLODSet BoneLODs;','''
#ifdef FABLE_RETAIL_CMESHBANKSTATEBLOCK_CLODSTATEBLOCK_ASSIGN_ONE
        CLODStateBlock& operator=(const CLODStateBlock& other);              // opt-in (row 0x00A2D6C0): out of line in retail, 0x00A2CF50. Declaration only.
#endif
''',after=False)
def FL(h,cls,sw,rows,*decl):                                                                # the flattened view of a class: a declaration-only switch right after its first 'public:'
    p=O+'engine/'+h if os.path.exists(O+'engine/'+h) else W+'engine/'+h; L=open(p,encoding='latin1',newline='').read().split('\n'); I=[i for i,l in enumerate(L) if l.rstrip('\r')=='class %s {'%cls]; assert len(I)==1,(h,I); k=next(i for i in range(I[0]+1,I[0]+40) if L[i].strip()=='public:' and ('__vftable' in L[i+1]+L[i+2] or L[i+1][:1]=='#'))
    L[k+1:k+1]=['#ifdef FABLE_RETAIL_%s_ONE'%sw,'    // Opt-in (%s) for the flattened view: both PDBs. Declaration only.'%rows]+['    '+x for x in decl]+['#endif']; os.makedirs(O+'engine',exist_ok=True); open(O+'engine/'+h,'w',encoding='latin1',newline='').write('\n'.join(L))
FL('CTCBerserk.h','CTCBerserk','CTCBERSERK_FLAT_SHOULDATTACKDECAPITATE','row 0x00857CB0','bool ShouldAttackDecapitate() const;                                 // 0x0078BFC0')
FL('CTCVillage.h','CTCVillage','CTCVILLAGE_FLAT_SETSTANCETOHERO','row 0x0089FE20','void SetStanceToHero(enum EVillageStanceToHero stance);              // 0x0065BFBC')
FL('CTCHeroExperience.h','CTCHeroExperience','CTCHEROEXPERIENCE_FLAT_GETEXPERIENCEPICKUPMULTIPLIER','row 0x008E7040','long GetExperiencePickUpMultiplier() const;                          // 0x006D6570')
FL('CTCInventoryItem.h','CTCInventoryItem','CTCINVENTORYITEM_FLAT_RETURNTOINVENTORY','row 0x007ED560','void ReturnToInventory();                                            // 0x005D8E50')
H('stlport/fable_deque.h','#ifdef FABLE_RETAIL_STLP_DEQUE_DTOR_DECL_ONLY','''
#ifdef FABLE_RETAIL_STLP_DEQUE_COPY_CTOR_DECL_ONLY_ONE
 // Opt-in (row 0x005959AB): the copy constructor declared only; retail calls the deque<NUISystem::CComponent*> instance out of line (0x0059B4FE).
 deque(const deque& x);
#endif
''',after=False,n=1,count=2)
H('stlport/fable_deque.h','template<class T,class Traits>struct _Deque_iterator:public _Deque_iterator_base<T> {','''
#ifdef FABLE_RETAIL_STLP_DEQUE_MDECREMENT_BODY_ONE
// Opt-in (row 0x005959AB): the STLport 4.6 body of the _M_decrement that FABLE_RETAIL_STLP_DEQUE_BACK_POP_BODIES declares;
// retail calls the deque<NUISystem::CComponent*> instance out of line (0x0059AC41).
template<class T> void _Deque_iterator_base<T>::_M_decrement(){if(_M_cur==_M_first){_M_set_node(_M_node-1);_M_cur=_M_last;}--_M_cur;}
#endif
''',after=False)
H('stlport/fable_deque.h','#if defined(FABLE_RETAIL_STLP_DEQUE_POP_BACK_AUX_BODY) && defined(FABLE_RETAIL_STLP_DEQUE_BACK_POP_BODIES)','''
#ifdef FABLE_RETAIL_STLP_DEQUE_DTOR_EXPANDED_ONE
// Opt-in (row 0x005959AB), with FABLE_RETAIL_STLP_DEQUE_DTOR_DECL_ONLY: the STLport 4.6 body of ~deque, expanded; ~_Deque_base stays declared
// only (retail calls it out of line, 0x0059AC77).
template<class T,class A> inline deque<T,A>::~deque(){std::_Destroy(this->_M_start,this->_M_finish);}
#endif
''',after=False)
FL('CTCPhysicsBase.h','CTCPhysicsBase','CTCPHYSICSBASE_FLAT_ISPHYSICSMESHTYPE','rows 0x006AFD30, 0x006B0170','bool IsPhysicsMeshTypeMesh() const;                                  // 0x006AFD30','bool IsPhysicsMeshTypeCylinder() const;                              // 0x006B0170')
