// ShowErrorMessage(ERRORMESSAGE_TYPE) -- shows the message on the UI manager instance
// Leaf: ?ShowErrorMessage@@YIXW4ERRORMESSAGE_TYPE@@@Z
// Retail: Fable.exe @ 0x0041E61B, 14 bytes, `__fastcall` (argument in ecx). Evidence: both callers (CMainGameComponent::Update 0x0041834C and
// CNewFrontendGameComponent::Update 0x0042DCE7) do `xor ecx,ecx ; call`; the body pushes that argument, fetches the
// singleton with GetInstance 0x0041E5F2 (allocates 0xD0 bytes and runs ctor 0x0041E3F6, which stores vtable
// 0x01230134 = NUISystem::CManager by RTTI) and calls CManager::ShowErrorMessage 0x0041DB84 (thiscall, `ret 4`).
// Shape: VC7.1 pushes the call argument before evaluating the object expression.
enum ERRORMESSAGE_TYPE;
namespace NUISystem {
class CManager {
public:
    static CManager* __fastcall GetInstance();
    void ShowErrorMessage(ERRORMESSAGE_TYPE message);
};
}

void __fastcall ShowErrorMessage(ERRORMESSAGE_TYPE type)
{
    NUISystem::CManager::GetInstance()->ShowErrorMessage(type);
}
