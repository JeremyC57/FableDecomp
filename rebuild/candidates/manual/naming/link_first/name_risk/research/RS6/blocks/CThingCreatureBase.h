// engine/CThingCreatureBase.h: goes in at the end of the class body; nothing changes for a file that does not define the macro
// class CThingCreatureBase
#ifdef FABLE_RETAIL_CTHINGCREATUREBASE_AUTOPLACENEAR_DECL
public:
    bool AutoPlaceNear(C3DVector const&, float);
#endif
// class CThingCreatureBase
#ifdef FABLE_RETAIL_CTHINGCREATUREBASE_GETCOMBATTYPEDEF_DECL
public:
    CCombatTypeDef const& GetCombatTypeDef() const;
#endif
// class CThingCreatureBase
#ifdef FABLE_RETAIL_CTHINGCREATUREBASE_GETRANDOMANIMFROMNAMEWITHFILTER_DECL
public:
    CAnimationEntry const& GetRandomAnimFromNameWithFilter(CCharString const&, CAnimFilterBase const&) const;
#endif
// class CThingCreatureBase
#ifdef FABLE_RETAIL_CTHINGCREATUREBASE_GETRANDOMLOADEDANIMFROMNAME_DECL
public:
    CAnimationEntry const* GetRandomLoadedAnimFromName(CCharString const&, bool) const;
#endif
// class CThingCreatureBase
#ifdef FABLE_RETAIL_CTHINGCREATUREBASE_GETSEX_DECL
public:
    ESex GetSex() const;
#endif
// class CThingCreatureBase
#ifdef FABLE_RETAIL_CTHINGCREATUREBASE_ISTHINGINFOV_DECL
public:
    bool IsThingInFOV(CThing const&, bool) const;
#endif
// class CThingCreatureBase
#ifdef FABLE_RETAIL_CTHINGCREATUREBASE_SETCURRENTACTION_DECL
public:
    bool SetCurrentAction(CCreatureActionBase const&);
#endif
