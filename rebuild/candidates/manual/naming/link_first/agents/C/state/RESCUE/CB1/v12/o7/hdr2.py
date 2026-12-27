exec(open(__import__('os').environ['L']+'/v12/o7/hdr.py').read())
ed('CMessageEventManager.h',("#ifdef FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDALL\n","""#ifdef FABLE_RETAIL_CMESSAGEEVENTMANAGER_FOREACH
 // Opt-in (account C, row 0x0089AC10 CGameScriptInterface::MsgOnLevelLoaded): Ego_r.pdb / FableWin.pdb member template
 // ??$ForEachMessage@V?$CFilter_Bind2@VCMessageEventFilter_IsOfType@@VCMessageEventFilter_OccuredBetween@@@@UCGameScriptInterface_MsgOnLevelLoaded_Callback@@@CMessageEventManager@@QBE?BJ..@Z
 // (const member, `const long` result, filter and callback by const reference), COMDAT 0x008AD050. Declaration only.
 template<class TFilter, class TCallback> const long ForEachMessage(const TFilter& filter, const TCallback& callback) const;
#endif
#ifdef FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDALL
"""))
ed('CTCLight.h',("""public:
 bool IsOverridden() const;
""","""public:
#ifdef FABLE_RETAIL_CTCLIGHT_ISOVERRIDDEN
 // Opt-in (account C, row 0x0089DF10 CGameScriptInterface::SetLightColour): ?IsOverridden@CTCLight@@QBE_NXZ is a function symbol of
 // FableWin.pdb and Ego_d.pdb (none in Ego_r.pdb); expanded at 0x0089DF59 (`mov cl,[eax+1Dh]`). No layout change.
 bool IsOverridden() const { return Overridden; }
#else
 bool IsOverridden() const;
#endif
"""))
ed('CTCDExperienceOrb.h',(" long GetExperiencePoints()const{return ExperiencePoints;}void OnCollected(CThing&);\n",""" long GetExperiencePoints()const{return ExperiencePoints;}void OnCollected(CThing&);
#ifdef FABLE_RETAIL_CTCDEXPERIENCEORB_SETTODECAYOVERTIME
 // Opt-in (account C, row 0x0089FBB0 CGameScriptInterface::CreateExperienceOrb): ?SetToDecayOverTime@CTCDExperienceOrb@@QAEX_N@Z is a function
 // symbol of FableWin.pdb and Ego_d.pdb (none in Ego_r.pdb); expanded at 0x0089FC3F (`mov byte ptr [esi+1Ch],0`). No layout change.
 void SetToDecayOverTime(bool decay) { DecayOverTime = decay; }
#endif
"""))
ed('CQuestManager.h',("#ifdef FABLE_RETAIL_CQUESTMANAGER_ISQUESTACTIVE\n","""#ifdef FABLE_RETAIL_CQUESTMANAGER_SETQUESTCARDOBJECTIVE
    // Opt-in (account C, row 0x00896A30 CGameScriptInterface::SetQuestCardObjective): Ego_r.pdb / FableWin.pdb
    // ?SetQuestCardObjective@CQuestManager@@QAE_NABVCCharString@@000@Z, out of line at 0x004B0D30. Declaration only.
    bool SetQuestCardObjective(const CCharString& quest_name, const CCharString& objective, const CCharString& region_1, const CCharString& region_2);   // 0x004B0D30
#endif
#ifdef FABLE_RETAIL_CQUESTMANAGER_CARDFROMSCRIPTNAME
    // Opt-in (account C, the same row; not together with _FAILUREBOOKKEEP or _BOASTUI, which declare it too): both PDBs, 0x004B0C80.
    CThing* GetActiveQuestCardFromScriptName(const CCharString& script_name) const;   // 0x004B0C80
#endif
#ifdef FABLE_RETAIL_CQUESTMANAGER_ISQUESTACTIVE
"""))
ed('NTCScriptedControl_CActionTalkBase.h',("""#ifdef FABLE_RETAIL_CACTIONTALKBASE_DEFAULTCAMERATAGS
""","""#ifdef FABLE_RETAIL_CACTIONTALKBASE_RESETLASTCAMERATAGINDEX
    // Opt-in (account C, row 0x0089B110 CGameScriptInterface::StartMovieSequence): ?ResetLastCameraTagIndex@CActionTalkBase@NTCScriptedControl@@SIXXZ is a
    // function symbol of FableWin.pdb and Ego_d.pdb (none in Ego_r.pdb); expanded at 0x0089B1EF. The two private statics are data symbols of all three:
    // ?DefaultCameraTagIndex@CActionTalkBase@NTCScriptedControl@@0JA and ?CameraLine@CActionTalkBase@NTCScriptedControl@@0W4ECameraLine@12@A. The first is -1
    // in the image and indexes DefaultCameraTags (0x00716DAA..0x00716DC0); 0x00712EB0 tells the three values of the second apart. No layout change.
public:
    static void __fastcall ResetLastCameraTagIndex() { DefaultCameraTagIndex = -1; CameraLine = CAMERA_LINE_NONE; }
private:
    enum ECameraLine { CAMERA_LINE_NONE, CAMERA_LINE_LEFT, CAMERA_LINE_RIGHT };
    static long DefaultCameraTagIndex;                                   // 0x01380C34
    static ECameraLine CameraLine;                                       // 0x013BAD00
protected:
#endif
#ifdef FABLE_RETAIL_CACTIONTALKBASE_DEFAULTCAMERATAGS
"""),("FABLE_STATIC_ASSERT(sizeof(NTCScriptedControl::CActionTalkBase) == 0x90);","FABLE_STATIC_ASSERT_AT(60, sizeof(NTCScriptedControl::CActionTalkBase) == 0x90);"))
ed('CTCTargetingAI.h',("#ifdef FABLE_RETAIL_CTCTARGETINGAI_SETSCRIPTTARGETOVERRIDE\n","""#ifdef FABLE_RETAIL_CTCTARGETINGAI_CALLED_SETSCRIPTTARGETOVERRIDE
    // Opt-in (account C, rows 0x008A03F0 and 0x008A0260, which call it, and its own row 0x008ABBA0): Ego_r.pdb / FableWin.pdb
    // ?SetScriptTargetOverride@CTCTargetingAI@@QAEXPAVCThingCreatureBase@@@Z. Declaration only.
    void SetScriptTargetOverride(CThingCreatureBase* target);            // 0x008ABBA0
#endif
#ifdef FABLE_RETAIL_CTCTARGETINGAI_CLASSTYPENAME
    // Opt-in (account C, the same rows): ?StatGetClassTypeName@CTCTargetingAI@@SI?AVCCharString@@XZ of FableWin.pdb and Ego_d.pdb (none in Ego_r.pdb), expanded at 0x008A0444. No layout change.
    static CCharString __fastcall StatGetClassTypeName() { return "CTCTargetingAI"; }
#endif
#ifdef FABLE_RETAIL_CTCTARGETINGAI_SETSCRIPTTARGETOVERRIDE
"""))
ed('CGameScriptInterfaceBase.h',("    virtual ~CGameScriptInterfaceBase();                                 // slot 0  0x006E7180 (scalar deleting)\n","""#ifndef FABLE_RETAIL_CGAMESCRIPTINTERFACE_IMPLICIT_DTORS
    virtual ~CGameScriptInterfaceBase();                                 // slot 0  0x006E7180 (scalar deleting)
#endif // else (account C, rows 0x006E7740 0x006E7D50 0x006E7150 0x006E7180): the class records of Ego_r.pdb and FableWin.pdb mark it as the compiler's
"""),("    virtual void AddLogBookEntry(const CWideString&, const CWideString&, const CWideString&, long) const = 0; // 308 0x0088FE00\n","""#ifdef FABLE_RETAIL_CGAMESCRIPTINTERFACE_LOGBOOK_CATEGORY
    // Opt-in (account C, the rows that write the class tables 0x0126009C and 0x01260F0C): the enum of both PDBs; include engine/CHeroLogBook.h first.
    virtual void AddLogBookEntry(const CWideString&, const CWideString&, const CWideString&, CHeroLogBook::CHeroLogBookEntry::ECategory) const = 0; // 308 0x0088FE00
#else
    virtual void AddLogBookEntry(const CWideString&, const CWideString&, const CWideString&, long) const = 0; // 308 0x0088FE00
#endif
"""))
ed('CGameScriptInterface.h',("    virtual ~CGameScriptInterface();                                     // slot 0  0x006E7D50 (vector deleting)\n","""#ifndef FABLE_RETAIL_CGAMESCRIPTINTERFACE_IMPLICIT_DTORS
    virtual ~CGameScriptInterface();                                     // slot 0  0x006E7D50 (vector deleting)
#endif // else (account C, rows 0x006E7740 0x006E7D50): the class records of Ego_r.pdb and FableWin.pdb mark it as the compiler's
"""),("    virtual void AddLogBookEntry(const CWideString&, const CWideString&, const CWideString&, long) const; // 308 0x0088FE00\n","""#ifdef FABLE_RETAIL_CGAMESCRIPTINTERFACE_LOGBOOK_CATEGORY
    virtual void AddLogBookEntry(const CWideString&, const CWideString&, const CWideString&, CHeroLogBook::CHeroLogBookEntry::ECategory) const; // 308 0x0088FE00
#else
    virtual void AddLogBookEntry(const CWideString&, const CWideString&, const CWideString&, long) const; // 308 0x0088FE00
#endif
"""),("""    bool                    AllowScreenFadingIfAlreadyFaded; // +0x2d
    unsigned char           _pad_0x2e[0x2];                  // +0x2e
    unsigned char           HeroSThing[0xc];                 // +0x30 CScriptThing
#ifdef FABLE_RETAIL_CGAMESCRIPTINTERFACE_SCRIPTTIMERS_MAP
""","""    bool                    AllowScreenFadingIfAlreadyFaded; // +0x2d
    unsigned char           _pad_0x2e[0x2];                  // +0x2e
#ifdef FABLE_RETAIL_CGAMESCRIPTINTERFACE_HEROSTHING
    // Opt-in (account C, rows 0x006E7740 0x006E7D50): the member with its type (both PDBs); include engine/CScriptThing.h first. Same 0xc bytes.
    CScriptThing            HeroSThing;                      // +0x30
#else
    unsigned char           HeroSThing[0xc];                 // +0x30 CScriptThing
#endif
#ifdef FABLE_RETAIL_CGAMESCRIPTINTERFACE_SCRIPTTIMERS_MAP
"""))
