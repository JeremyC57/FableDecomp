// engine/CSalPlatform.h: goes in at the end of the class body; nothing changes for a file that does not define the macro
// class CSalContext
#ifdef FABLE_RETAIL_CSALCONTEXT_ALLOCATEHW2DVOICE_DECL
public:
    int AllocateHw2DVoice(CCodaSource const*, CSalVoice**);
#endif
// class CSalContext
#ifdef FABLE_RETAIL_CSALCONTEXT_ALLOCATEHW3DVOICE_DECL
public:
    int AllocateHw3DVoice(CCodaSource const*, CSalVoice**);
#endif
// class CSalContext
#ifdef FABLE_RETAIL_CSALCONTEXT_ALLOCATESW2DVOICE_DECL
public:
    int AllocateSw2DVoice(CCodaSource const*, CSalVoice**);
#endif
// class CSalContext
#ifdef FABLE_RETAIL_CSALCONTEXT_RELEASEVOICE_DECL
public:
    void ReleaseVoice(CSalVoice*);
#endif
