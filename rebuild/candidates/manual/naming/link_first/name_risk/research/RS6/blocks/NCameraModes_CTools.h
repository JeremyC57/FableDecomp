// engine/NCameraModes_CTools.h: goes in at the end of the class body; nothing changes for a file that does not define the macro
// class NCameraModes::CTools
#ifdef FABLE_RETAIL_NCAMERAMODES_CTOOLS_ISLINEOFSIGHT_DECL
public:
    bool IsLineOfSight(C3DVector const&, C3DVector const&, C3DVector&, C3DVector&, float&, CThing const**, NCameraModes::CTools::ELOSTest, bool) const;
#endif
