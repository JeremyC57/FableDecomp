// CTCBetting: class body of headers/CTCBetting.h (complete header there)
class CTCBetting:public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual void DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo &);
    virtual void ProcessInput(const CInputEvent &, CProcessedInput &, CInputProcessBetting *);

public:
#ifdef FABLE_RETAIL_BETTING_PROCESS_INPUT
 unsigned long PlaySoundW(const CCharString&);
#endif
#ifdef FABLE_RETAIL_CTCBETTING_GETBET
 // Opt-in (rows 0x007E50C0 / 0x007E5680): FableWin.pdb ?GetBet@CTCBetting@@QAE?AVCWideString@@XZ. Declaration only.
 CWideString GetBet();
#endif
 CWideString GetPlayersMoney();
 CWideString GetText(unsigned long);
 void GetHeroStats(CTCHeroStats**);
#ifdef FABLE_RETAIL_CTCBETTING_CTOR
 // NF56 opt-in (row 0x007E57C0): Ego_r.pdb 0x007E0C10 / FableWin.pdb 0x02799760 ??0CTCBetting@@QAE@AAVCThing@@@Z. Declaration only.
 CTCBetting(class CThing& thing);                                     // 0x007E57C0
#endif
private:
 bool Active;
 std::vector<CEnginePrimitiveHandle> BetHandles,MoneyHandles;
 long FrameBetWasLastChanged,FrameBetChangeStarted,Mult,FrameToStart,PreviousDonation;
};
