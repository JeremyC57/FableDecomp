// engine/NGraphicAppearance_CTCGraphicAppearance.h: goes in at the end of the class body; nothing changes for a file that does not define the macro
// class NGraphicAppearance::CTCGraphicAppearance
#ifdef FABLE_RETAIL_NGRAPHICAPPEARANCE_CTCGRAPHICAPPEARANCE_GETDUMMYOBJECT_DECL
public:
    bool GetDummyObject(CCharString const&, long, unsigned long, C3DVector&, CRightHandedSet&, float) const;
#endif
// class NGraphicAppearance::CTCGraphicAppearance
#ifdef FABLE_RETAIL_NGRAPHICAPPEARANCE_CTCGRAPHICAPPEARANCE_GETNODUMMYOBJECTS_DECL
public:
    long GetNoDummyObjects(CCharString const&, float) const;
#endif
// class NGraphicAppearance::CTCGraphicAppearance
#ifdef FABLE_RETAIL_NGRAPHICAPPEARANCE_CTCGRAPHICAPPEARANCE_GETNOHELPERPOINTS_DECL
public:
    long GetNoHelperPoints(CCharString const&, float) const;
#endif
