// NUISystem::CManager::IsKeyPressed(EUsedKeys key) -- unless UI input is locked (+0x30), ask the input manager whether a key-pressed event (event type 1) for the engine key mapped to this UI key is queued, then drop that event from the queue; false while locked
// Leaf: ?IsKeyPressed@CManager@NUISystem@@QAE_NW4EUsedKeys@12@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0041E10D, length 97 bytes. Frame-pointer size TU: `#pragma optimize("y", off)` + `("s", on)`.
// Identity (LF18, kit LF18_KEYPRESSED_1): Ego_r.pdb and FableWin.pdb name two NUISystem::CManager key tests with this signature,
//   ?IsKeyPressed@CManager@NUISystem@@QAE_NW4EUsedKeys@12@@Z and ?IsKeyHeld@CManager@NUISystem@@QAE_NW4EUsedKeys@12@@Z. Ego_r ui_manager.obj
//   keeps them in that order (IsKeyPressed 0x0042E984, 97 bytes, then IsKeyHeld 0x0042E9E5, 95 bytes), as retail keeps 0x0041E10D (97 bytes)
//   before 0x0041E16E (95 bytes); FableWin's two bodies differ only in the event type pushed to IsKeyboardEventInQueue (IsKeyPressed
//   0x01AE5895 `push 1`, IsKeyHeld 0x01AE596B `push 2`), and this body pushes 1 where 0x0041E16E pushes 2. Was IsKeyHeld's spelling, shared
//   with 0x0041E16E (group-1 collision).
// Callees: CInputEvent::CInputEvent @ 0x00A04410 (manifest label CDefaultEngineMemoryInit is a byte-twin), the key map's operator[]
//   @ 0x0042D201 (map<EUsedKeys, long>), CInputManager::IsKeyboardEventInQueue(EInputEventType, EInputKey, CInputEvent&) @ 0x009F50A0,
//   CInputManager::RemoveEventFromQueue @ 0x009F4F70, ~CInputEvent @ 0x00A03B30.
// Layout (retail NUISystem::CManager): input manager +0x20, key map +0x24, input-locked word +0x30; CInputEvent is a 0x34-byte frame local
//   with its device-type word at +0x20. The model stays row-local as at HEAD: the generated engine/CManager.h is a flat global
//   `struct CManager` (Ego_r donor), not NUISystem::CManager, so it would mangle another name.
// Shape: the input manager is a named local loaded BEFORE the state store and the map lookup (edi), the result parked in bl across the
//   removal and the event destructor; the locked arm (`xor al,al`) sits at the end, so the lookup is the nested `if`.
#pragma optimize("y", off)
#pragma optimize("s", on)
enum EInputEventType { EIET_KEY_DOWN = 1 };
enum EInputKey { EIK_NONE = 0 };
class CInputEvent { public:
    unsigned char _pad00[0x20];
    long          m_state;                         // +0x20
    unsigned char _pad24[0x10];
    CInputEvent();                                 // 0x00A04410
    ~CInputEvent();                                // 0x00A03B30
};
class CInputManager { public:
    bool IsKeyboardEventInQueue(EInputEventType type, EInputKey key, CInputEvent& event) const;   // 0x009F50A0 (Ego_r.pdb const, reference)
    void RemoveEventFromQueue(const CInputEvent& event);                                          // 0x009F4F70
};
namespace NUISystem {
class CManager { public:
    enum EUsedKeys { EUK_NONE };
    struct CKeyMap {
        long& operator[](const EUsedKeys& key);    // 0x0042D201
        unsigned char _d[8];
    };
    unsigned char  _pad00[0x20];
    CInputManager* m_pInputManager;                // +0x20
    CKeyMap        m_keyMap;                       // +0x24
    unsigned char  _pad2c[4];
    long           m_inputLocked;                  // +0x30
    bool IsKeyPressed(EUsedKeys key);
};
bool CManager::IsKeyPressed(EUsedKeys key)
{
    if (m_inputLocked == 0) {
        CInputEvent event;
        CInputManager* input = m_pInputManager;
        event.m_state = 2;
        bool pressed = input->IsKeyboardEventInQueue(EIET_KEY_DOWN, (EInputKey)m_keyMap[key], event);
        m_pInputManager->RemoveEventFromQueue(event);
        return pressed;
    }
    return false;
}
}