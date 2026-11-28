// CCreatureAction_DragonFlight::Initialise  0x008f2ae0
// push esi; mov esi,ecx; call base::Initialise; fild [esi+0x10]; fmul [g];
// call __ftol; mov [esi+0x14],eax; ret


struct CCreatureAction_Base
{
    virtual void Initialise();
};

class CCreatureAction_DragonFlight : public CCreatureAction_Base
{ public:
    // vtable ptr at +0x00
    char pad4[0x10 - 4]; // bring field10 to offset 0x10
    int  TotalTime;        // [esi+0x10]
    int  ActionTime;        // [esi+0x14]
    virtual void Initialise();
};

// base initialise: __fastcall (this in ecx, no stack args) -> model __fastcall
// Naming (NF481 gen): 0x00857520 ?Initialise@CCombatActionBase@@UAEXXZ (was ?CCreatureAction_Base_Initialise@@YIXPAUCCreatureAction_Base@@@Z, MEMBER)
class CCombatActionBase { public: virtual void Initialise(void); };  /* NF481: PDB declaration (bodiless, r3) */

void CCreatureAction_DragonFlight::Initialise()
{
    reinterpret_cast<CCombatActionBase*>(this)->Initialise();
    this->ActionTime = (int)((float)this->TotalTime * 0.5f);
}