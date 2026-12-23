// engine/CTCVillage.h: goes in at the end of the class body; nothing changes for a file that does not define the macro
// class CTCVillage
#ifdef FABLE_RETAIL_CTCVILLAGE_ISTHEREACRATEPUTDOWNTASK_DECL
public:
    bool IsThereACratePutDownTask() const;
#endif
// class CTCVillage
#ifdef FABLE_RETAIL_CTCVILLAGE_SETCROPTASKASACCEPTEDBYTHING_DECL
public:
    bool SetCropTaskAsAcceptedByThing(CVillageTaskPickCrops&, CThing const&);
#endif
// class CTCVillage
#ifdef FABLE_RETAIL_CTCVILLAGE_SETGUARDWARNINGHERO_DECL
public:
    void SetGuardWarningHero(CThingAICreature*);
#endif
