#ifdef FABLE_RETAIL_CENGINEPRIMITIVERENDERER_VIRTUAL_MODEL
    // Opt-in: the remaining CEngineComponent overrides of the +0x268 table 0x012A1348 (Ego_r.pdb / FableWin.pdb; with the _LOADNEWSCENE and
    // _RENDER opt-ins the table is retail's in all 13 slots). Declarations only: no layout change.
    virtual void FrameStart(const CEngineComponentParams& params);       // slot 1 0x00B32660
    virtual void FrameEnd(const CEngineComponentParams& params);         // slot 2 0x00B32820
    virtual CCharString GetConsoleEnableFunctionName();                  // slot 9 0x00B38C90
    virtual ~CEnginePrimitiveRenderer();                                 // 0x00B33520 (without it VC7.1 writes a second, different body)
#endif
