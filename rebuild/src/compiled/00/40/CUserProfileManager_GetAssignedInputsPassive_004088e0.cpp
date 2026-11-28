class CActionInputControl { public: int x; };
struct Vec { CActionInputControl* begin; CActionInputControl* end; };
// Naming (NF481 gen): 0x004085F0 ?ResetAssignedInputs@CUserProfileManager@@QAEXXZ (was ?Populate@@YIXPAVCUserProfileManager@@@Z, MEMBER)
class CUserProfileManager { public:
    char pad[0x54];
    Vec inputs;
public: void ResetAssignedInputs(void);  /* NF481: PDB member added to the row's model */ };


Vec* __fastcall CUserProfileManager_GetAssignedInputsPassive(CUserProfileManager* self)
{
    Vec* v = &self->inputs;
    if (v->begin == v->end)
        reinterpret_cast<CUserProfileManager*>(self)->ResetAssignedInputs();
    return v;
}