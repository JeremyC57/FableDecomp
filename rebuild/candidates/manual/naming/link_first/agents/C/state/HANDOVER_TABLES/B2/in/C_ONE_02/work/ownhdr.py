"""ownhdr.py: the kit's new header switches, laid on HEAD's text -> t/own (then hdrmin.py w/C_ONE_02 t/own). H(header, anchor text of one line, block, after=True, n=which)"""
import os
W=os.environ['W']+'/rebuild/include/engine/'; O='t/own/rebuild/include/engine/'; os.makedirs(O,exist_ok=True)
for f in os.listdir(O): os.remove(O+f)
def H(h,anchor,block,after=True,n=0,count=1):
    p=O+h if os.path.exists(O+h) else W+h; t=open(p,encoding='latin1',newline='').read(); nl='\r\n' if '\r\n' in t else '\n'
    L=t.split(nl); I=[i for i,l in enumerate(L) if anchor in l]; assert len(I)==count,(h,anchor,I); i=I[n]+(1 if after else 0)
    L[i:i]=block.strip('\n').split('\n'); open(O+h,'w',encoding='latin1',newline='').write(nl.join(L))
H('CEnvironmentSpellEffectInterpolator.h','friend struct CEnvironmentSpellEffectInterpolatorLayout;','''
#ifdef FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERPOLATOR_RADIALBLURFADETO_ONE
public:
    // Opt-in (rows 0x006B84E0, 0x006B8550): the parameter-block overload of both PDBs, 0x006B84E0. Declaration only.
    void* RadialBlurFadeTo(float time, NScreenEffect::ScreenEffectPriority priority, const CEnvironmentSpellEffectInterface::CRadialBlurParams& params);
#endif
''')
H('CDefendingCombatantInfo.h','float RotationAngle;float DeltaRotation;long Index;float RingThickness;','''
#ifdef FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_CCOMBATRING_GETATTACKERPRONG_ONE
  // Opt-in (row 0x006E8790): the non-const getter, 0x006E8790 ?GetAttackerProng@CCombatRing@CDefendingCombatantInfo@@QAEPAVCProng@2@ABVCThingCreatureBase@@@Z. Declaration only.
  CProng* GetAttackerProng(const CThingCreatureBase& attacker);
#endif
''',after=False)
H('CRandomAppearanceMorph.h','#ifdef FABLE_RETAIL_CRANDOMAPPEARANCEMORPH_DTOR_DECL','''
#ifdef FABLE_RETAIL_CRANDOMAPPEARANCEMORPH_CTOR_ONE
    CRandomAppearanceMorph();   // opt-in (row 0x00675BE0): both PDBs, 0x0086C4D0. Declaration only.
#endif
''',after=False)
H('CTCSpecialAbilities.h','class CTCSpecialAbilities:public CTCBase {','''
#ifdef FABLE_RETAIL_CTCSPECIALABILITIES_CUNDEADFOLLOWER_ONE
public:
    class CUndeadFollower;   // opt-in (rows 0x0072D510, 0x0072D910): only the name, for the type of the list's nodes
private:
#endif
#ifdef FABLE_RETAIL_CTCSPECIALABILITIES_EWEAPON_STATE_ONE
public:
    // Opt-in (rows 0x0079F680, 0x007C8660): the enumeration as the type records of Ego_r.pdb, Ego_d.pdb and FableWin.pdb have it.
    enum EWEAPON_STATE { EMPTY_HANDED = 0, WEAPON_IN_HAND = 1, BOW_IN_HAND = 2 };
private:
#endif
''')
H('CTCBerserk.h','bool CanBerserkBlock() const;','''
#endif
#ifdef FABLE_RETAIL_CTCBERSERK_GETSUPERRUMBLE_ONE
public: void GetSuperRumble(float& level, float& smoothness, float& attack, float& decay) const;   // opt-in (row 0x0078BE70): both PDBs, 0x0078BE70. Declaration only.
''')
H('CTCBulletTime.h','void ImmediateCancel();','''
#ifdef FABLE_RETAIL_CTCBULLETTIME_CANCELFORCUTSCENE_ONE
    void CancelForCutscene();                                            // opt-in (row 0x0079C660): both PDBs, 0x0079C660. Declaration only.
#endif
''')
H('CTCWillLightning.h','long             WeaponState;                            // +0x0c','''
#ifdef FABLE_RETAIL_CTCWILLLIGHTNING_SETWEAPONSTATE_ONE
    void SetWeaponState(CTCSpecialAbilities::EWEAPON_STATE state);   // opt-in (row 0x0079F680, with engine/CTCSpecialAbilities.h before): both PDBs. Declaration only.
#endif
''')
H('CTCHeroSpecialMovement.h','virtual void OnCreate();','''
#ifdef FABLE_RETAIL_CTCHEROSPECIALMOVEMENT_ISAVAILABLEFORSPRINT_ONE
    bool IsAvailableForSprint() const;   // opt-in (row 0x007E0700): both PDBs, 0x007E0700. Declaration only.
#endif
''')
H('NEntityEvents_CEventHitBase.h','CCountedPointer<CHitParameters> PHitParams;','''
#ifdef FABLE_RETAIL_NENTITYEVENTS_CEVENTHITBASE_GETBUILDUPTIME_ONE
    float GetBuildupTime() const;        // opt-in (row 0x00810F30): both PDBs, 0x00810F30. Declaration only.
#endif
''')
H('CTCBoastingPodium.h',' virtual void FrameUpdate();','''
#ifdef FABLE_RETAIL_CTCBOASTINGPODIUM_ONHEROBOAST_ONE
 void OnHeroBoast(long,class CThingCreatureBase&);   // opt-in (row 0x00813C50): both PDBs, 0x00813C50. Declaration only.
#endif
''')
H('CTCFireballSpell.h','    void CancelMove();','''
#ifdef FABLE_RETAIL_CTCFIREBALLSPELL_SETWEAPONSTATE_ONE
    void SetWeaponState(CTCSpecialAbilities::EWEAPON_STATE state);   // opt-in (row 0x007C8660, with engine/CTCSpecialAbilities.h before): both PDBs. Declaration only.
#endif
''')
H('CFileFormatBrush.h','long NumberOfThingsToMove,NumberOfThingsToDelete,NumberOfThingsToAdd;','''
#ifdef FABLE_RETAIL_CFILEFORMATBRUSH_CONVERTFROMOLD_ONE
 void ConvertFromOld(const COldFileFormatBrush* old_thing);   // opt-in (row 0x0081E4F0): FableWin.pdb and Ego_d.pdb, 0x0081E4F0. Declaration only.
#endif
''')
H('CThingBodyReorienter.h','    void ReorientBodyYZForSlopes();','''
#ifdef FABLE_RETAIL_CTHINGBODYREORIENTER_SETSTILLCHECKINGFORREORIENTATIONANGLE_ONE
    void SetStillCheckingForReorientationAngle(bool checking);   // opt-in (row 0x00863260): both PDBs, 0x00863260. Declaration only.
#endif
''')
H('CCombatSequenceBase.h','    bool IsZoneValid() const;','''
#ifdef FABLE_RETAIL_CCOMBATSEQUENCEBASE_STOP_ONE
    void Stop();                                                           // opt-in (row 0x008B0640): both PDBs, 0x008B0640. Declaration only.
#endif
''')
H('CAIStateGroup_OpinionReactionRoot.h','#ifdef FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_CALLINGCHILDREN','''
#ifdef FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_COMMENTTOSELFISRUNNABLE_ONE
    bool CommentToSelfIsRunnable();                                     // opt-in (row 0x00984B40): both PDBs, private, 0x00984B40. Declaration only.
#endif
''',after=False)
H('CDataOutputStream.h','    void WriteFloat(float value);','''
#ifdef FABLE_RETAIL_CDATAOUTPUTSTREAM_WRITEPIXELFORMAT_ONE
    void WritePixelFormat(const class CPixelFormat& format); // opt-in (rows 0x00993F60, 0x009FD1E0): both PDBs, 0x00993F60. Declaration only.
#endif
''',n=0,count=2)
H('CSmallVector.h','    ~CSmallVector() { delete [] Start; Start = 0; Size = 0; }','''
#ifdef FABLE_RETAIL_CSMALLVECTOR_ERASE_ONE
    T* erase(T* position);   // opt-in (row 0x008709F0): both PDBs, out of line in retail. Declaration only.
#endif
''')
H('CBankFile.h','#if defined(FABLE_RETAIL_CBANKFILE_ENTRY_VALIDITY_PASS33) && !defined(FABLE_RETAIL_CBANKFILE_ENTRYQUERY)','''
#ifdef FABLE_RETAIL_CBANKFILE_GETMAXENTRYINDEX_ONE
    long GetMaxEntryIndex() const;                                       // opt-in (row 0x009CC350): both PDBs, 0x009CC350. Declaration only.
#endif
''',after=False)
H('CRandomAppearanceMorph.h','  CBodyPartMesh():MeshIndex(0),Priority(0){}','''
#endif
#ifdef FABLE_RETAIL_CRANDOMAPPEARANCEMORPH_CBODYPARTMESH_CTOR_ONE
  CBodyPartMesh(long mesh_index,long priority):MeshIndex(mesh_index),Priority(priority){}   // opt-in (row 0x0086BDE0): FableWin.pdb and Ego_d.pdb, expanded there
''')
H('CHitParameters.h','    CDefPointer<const CMaterialDef> PHitMaterialDef;','''
#ifdef FABLE_RETAIL_CHITPARAMETERS_GETSHOTBUILDUPTIME_ONE
public:
    float GetShotBuildupTime() const { return ShotBuildupTime; }   // opt-in (row 0x00810F30): FableWin.pdb and Ego_d.pdb, inline in retail
private:
#endif
''',after=False)
