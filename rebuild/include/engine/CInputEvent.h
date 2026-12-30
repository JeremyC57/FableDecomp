#ifndef FABLE_ENGINE_CINPUTEVENT_H
#define FABLE_ENGINE_CINPUTEVENT_H
// CInputEvent (Ego_r.pdb, class V, 0x34 bytes; the landed members' model, rows 0x00A03B40 / 0x00A03B70 / 0x00A04410):
// UInputEventData Data +0x00 (32-byte union), EInputDeviceType DeviceType +0x20, long DeviceNumber +0x24,
// EInputEventType Type +0x28, float CurrentTime +0x2C, float StartTime +0x30.
// Member functions (Ego_r.pdb, in donor order ??1 0x00B6E5F0, GetType 0x00B6E600, GetKey 0x00B6E630, ??0 0x00B6EFE0;
// retail 0x00A03B30 `ret`, 0x00A03B40, 0x00A03B70, 0x00A04410): the constructor and the empty destructor are out of line.
// The enum types' enumerator names are not in the repo's PDB extracts: declared without enumerators (landed convention).
#include "rebuild_abi.h"
#if defined(FABLE_RETAIL_CINPUTEVENT_ACCESSORS) || defined(FABLE_RETAIL_CINPUTEVENT_JOYSTICK_SETTERS)
class C2DVector;
#endif
#ifdef FABLE_RETAIL_CINPUTEVENT_MOUSE_SETTERS
class C2DVector;
class C3DVector;
#endif
enum EInputKey {
#ifdef FABLE_RETAIL_ACTION_NAME_PASS33
    KB_NULL=0, KB_LSHIFT=42, KB_RSHIFT=54, KB_SPACE=57,
#endif
#ifdef FABLE_RETAIL_CMAINGAMECOMPONENT_INIT_PASS30
    KB_HASH = 0x29  // EInputKey in FableWin 0x26D4, Ego_r 0x3094, and Ego_d 0x26D4.
#endif
};
#ifdef FABLE_RETAIL_PROCESS_ROLLING_PASS30
enum EInputDeviceType { INPUT_DEVICE_TYPE_NULL, INPUT_DEVICE_TYPE_JOYSTICK, INPUT_DEVICE_TYPE_KEYBOARD, INPUT_DEVICE_TYPE_MOUSE };
#else
enum EInputDeviceType { };
#endif
#if defined(FABLE_RETAIL_CINPUTEVENT_KEYBOARD_SETTERS)
// Opt-in (row 0x009F50A0): the first values of the enum in all three PDBs (IE_NULL, IE_KEY_PRESSED, IE_KEY_HELD, IE_KEY_RELEASED).
enum EInputEventType { IE_NULL, IE_KEY_PRESSED, IE_KEY_HELD, IE_KEY_RELEASED };
#elif defined(FABLE_RETAIL_CINPUTEVENT_ALL_EVENTTYPES)
// Opt-in (row 0x0066F060): every enumerator as the enum's record in Ego_d.pdb lists it.
enum EInputEventType {
    IE_NULL, IE_KEY_PRESSED, IE_KEY_HELD, IE_KEY_RELEASED, IE_LMB_PRESSED, IE_LMB_HELD, IE_LMB_RELEASED, IE_MMB_PRESSED, IE_MMB_HELD,
    IE_MMB_RELEASED, IE_RMB_PRESSED, IE_RMB_HELD, IE_RMB_RELEASED, IE_MOUSE_MOVEMENT, IE_MOUSE_WHEEL_MOVEMENT, IE_CHAR_PRESSED, IE_CHAR_RELEASED,
    IE_JOYSTICK_POSITION, IE_JOYSTICK_POSITION2, IE_JOYSTICK_BUTTON_PRESSED, IE_JOYSTICK_BUTTON_HELD, IE_JOYSTICK_BUTTON_RELEASED,
    IE_MB4_PRESSED, IE_MB5_PRESSED, IE_MB6_PRESSED, IE_MB7_PRESSED, IE_MB8_PRESSED, IE_MB4_HELD, IE_MB5_HELD, IE_MB6_HELD, IE_MB7_HELD, IE_MB8_HELD,
    IE_MB4_RELEASED, IE_MB5_RELEASED, IE_MB6_RELEASED, IE_MB7_RELEASED, IE_MB8_RELEASED
};
#elif defined(FABLE_RETAIL_KEYBOARD_MAINTAINED_TIME_PASS30)
// Ego_d TPI 0x26D2. UpdateMaintainedEvents tests this value before restamping a key.
enum EInputEventType { IE_KEY_HELD = 2 };
#else
enum EInputEventType { };
#endif
union UInputEventData {                                                  // 32 bytes (Ego_r.pdb: two anonymous structs)
    unsigned char Raw[0x20];
};
class CInputEvent {
public:
#ifdef FABLE_RETAIL_CINPUTMANAGER_UPDATE_PASS29
    void SetAsCharPressed(wchar_t character,double time);
    void SetAsCharReleased(wchar_t character,double time);
#endif
    CInputEvent();                                                       // 0x00A04410 ??0CInputEvent@@QAE@XZ
    ~CInputEvent();                                                      // 0x00A03B30 ??1CInputEvent@@QAE@XZ
#ifdef FABLE_RETAIL_CINPUTEVENT_COPY
    // Opt-in (chunk 760, row 0x009F5690 CInputEventPackage(CAFile&)): FableWin.pdb ??0CInputEvent@@QAE@ABV0@@Z, out of line in
    // retail (0x009E4850, called by push_back's placement copy).
    CInputEvent(const CInputEvent&);                                     // 0x009E4850
#endif
#ifdef FABLE_RETAIL_KEYBOARD_MAINTAINED_TIME_PASS30
    void SetCurrentTime(double time) { CurrentTime = static_cast<float>(time); }
#endif
    EInputEventType GetType() const;                                     // 0x00A03B40 ?GetType@CInputEvent@@QBE?AW4EInputEventType@@XZ
#ifdef FABLE_RETAIL_INPUT_WHEEL_PASS33
    float GetMouseWheelMovement() const;
    float GetJoystickButtonPressureFraction() const;
#endif
    EInputKey GetKey() const;                                            // 0x00A03B70 ?GetKey@CInputEvent@@QBE?AW4EInputKey@@XZ
#ifdef FABLE_RETAIL_CINPUTEVENT_GETCHAR
    // Opt-in (NF62, row 0x00691AE0 CInputProcessPhotojournalCapture::ProcessInput): Ego_r.pdb ?GetChar@CInputEvent@@QBE_WXZ (retail
    // 0x00A03B80, `mov ax,[ecx] ; ret`; wchar_t is unsigned short in the VC7.1 retail build, so it binds ?GetChar@CInputEvent@@QBEGXZ).
    unsigned short GetChar() const;                                      // 0x00A03B80
#endif
#ifdef FABLE_RETAIL_CINPUTEVENT_DEVICETYPE
    // Retail opt-in (agent1022, row 0x00691D70): Ego_r.pdb ?GetDeviceType@CInputEvent@@QBE?AW4EInputDeviceType@@XZ, retail 0x00A03B50
    // (`mov eax,[ecx+20h] ; ret`, DeviceType +0x20). Declaration only.
    EInputDeviceType GetDeviceType() const;                              // 0x00A03B50
#endif
#ifdef FABLE_RETAIL_CINPUTEVENT_ACCESSORS
    // Retail opt-in (chunk 791, row 0x004963A0 CFrontendGameComponent::Input): three more out-of-line accessors, declarations only
    // (no layout change). Ego_r.pdb / FableWin.pdb ?GetDeviceNumber@CInputEvent@@QBEJXZ (0x00A03B60), ?GetJoystickButton@CInputEvent@@QBEJXZ
    // (0x00A03B90) and ?GetJoystickPosition@CInputEvent@@QBE?AVC2DVector@@XZ (0x00A043A0, hidden result: 0x00496433 pushes the
    // result slot and passes the event in ecx).
    long GetDeviceNumber() const;                                        // 0x00A03B60
    long GetJoystickButton() const;                                      // 0x00A03B90
    C2DVector GetJoystickPosition() const;                               // 0x00A043A0
#endif
#ifdef FABLE_RETAIL_CINPUTEVENT_GETMOUSEMOVEMENT
    // Opt-in (wfA2, row 0x0068CB90): Ego_r.pdb / FableWin.pdb ?GetMouseMovement@CInputEvent@@QBE?AVC3DVector@@XZ, out of line in retail
    // at 0x00A043D0 (landed; hidden result). Declaration only (needs C3DVector declared by the includer).
    C3DVector GetMouseMovement() const;                                  // 0x00A043D0
#endif
#ifdef FABLE_RETAIL_CINPUTEVENT_JOYSTICK_SETTERS
    // Retail opt-in (chunk 792, row 0x00AB6E40 CJoystickDX::UpdateEvents): the joystick setters, declarations only (no layout
    // change). Ego_r.pdb / FableWin.pdb spellings; retail addresses from the event type each one stores (+0x28: 17 position,
    // 18 position 2, 19 pressed, 20 held, 21 released; Held 0x00A040D0 is already bound under its PDB name) and from UpdateEvents,
    // which builds the primary-stick event (XAxis/YAxis) with 0x00A04030 and the second-stick event (XAxis2/YAxis2) with 0x00A04060.
    // UpdateEvents pushes (button, 0 pressure, &position, double time): the PDB parameter order (J M ABVC2DVector N).
    void SetAsJoystickButtonPressed(long button, float pressure, const C2DVector& position, double time);    // 0x00A04090
    void SetAsJoystickButtonHeld(long button, float pressure, const C2DVector& position, double time);       // 0x00A040D0
    void SetAsJoystickButtonReleased(long button, float pressure, const C2DVector& position, double time);   // 0x00A04110
    void SetAsJoystickPosition(const C2DVector& position, double time);                                     // 0x00A04030
    void SetAsJoystickPosition2(const C2DVector& position, double time);                                    // 0x00A04060
#endif
#ifdef FABLE_RETAIL_CINPUTEVENT_KEYBOARD_SETTERS
    // Opt-in (row 0x009F50A0): ?SetAsKeyboardKeyPressed@CInputEvent@@QAEXW4EInputKey@@N@Z and ...Held@ / ...Released@...@@NN@Z in all three
    // PDBs. Declarations only.
    void SetAsKeyboardKeyPressed(EInputKey key, double time);                                               // 0x00A03BF0
    void SetAsKeyboardKeyHeld(EInputKey key, double start_time, double time);                               // 0x00A03C20
    void SetAsKeyboardKeyReleased(EInputKey key, double start_time, double time);                           // 0x00A03C50
#endif
#ifdef FABLE_RETAIL_CINPUTEVENT_MOUSE_SETTERS
    // Retail opt-in (chunk Q6, row 0x00A66FD0 CMouse::ProcessMaintainedEventsFromEvent): the mouse accessor and held-button setters,
    // declarations only (no layout change); Ego_r.pdb spellings ?GetMousePos@CInputEvent@@QBE?AVC2DVector@@XZ and
    // ?SetAs{Left,Right,Middle}MouseButtonHeld@CInputEvent@@QAEXABVC2DVector@@ABVC3DVector@@NN@Z / ?SetAsExtraMouseButtonHeld@...NNJ@Z.
    C2DVector GetMousePos() const;                                                                                       // 0x00A04380
    void SetAsLeftMouseButtonHeld(const C2DVector& pos, const C3DVector& movement, double startTime, double currentTime);   // 0x00A03D10
    void SetAsRightMouseButtonHeld(const C2DVector& pos, const C3DVector& movement, double startTime, double currentTime);  // 0x00A03E70 (stores type 0xB)
    void SetAsMiddleMouseButtonHeld(const C2DVector& pos, const C3DVector& movement, double startTime, double currentTime); // 0x00A03DC0 (stores type 8)
    void SetAsExtraMouseButtonHeld(const C2DVector& pos, const C3DVector& movement, double startTime, double currentTime,
                                   long button);                                                                          // 0x00A03F20
#endif
#ifdef FABLE_RETAIL_INPUT_EVENT_UNION_PASS29
    class UInputEventData {
    public:
#ifdef FABLE_RETAIL_PASS31_INPUT_EVENT_DATA_DFLT
        // FableWin publishes the default constructor; CInputEvent constructs this member.
        UInputEventData() {}
#endif
        union {
            EInputKey Key;
            struct { C3DVector HeldMouseMovement, MouseMovement; C2DVector MousePos; };
            wchar_t Char;
            struct { C2DVector JoystickPos; unsigned char JoystickButton; float JoystickButtonPressure; };
        };
        FABLE_FORCEINLINE UInputEventData(const UInputEventData& o) {
            Key=o.Key; HeldMouseMovement.X=o.HeldMouseMovement.X; HeldMouseMovement.Y=o.HeldMouseMovement.Y; HeldMouseMovement.Z=o.HeldMouseMovement.Z; MouseMovement.X=o.MouseMovement.X; MouseMovement.Y=o.MouseMovement.Y; MouseMovement.Z=o.MouseMovement.Z;
            MousePos.X=o.MousePos.X; MousePos.Y=o.MousePos.Y; Char=o.Char; JoystickPos.X=o.JoystickPos.X; JoystickPos.Y=o.JoystickPos.Y;
            JoystickButton=o.JoystickButton; JoystickButtonPressure=o.JoystickButtonPressure;
        }
    };
#endif
    UInputEventData  Data;                                               // +0x00
    EInputDeviceType DeviceType;                                         // +0x20
    long             DeviceNumber;                                       // +0x24
    EInputEventType  Type;                                               // +0x28
    float            CurrentTime;                                        // +0x2C
    float            StartTime;                                          // +0x30
};
FABLE_STATIC_ASSERT_AT(78, sizeof(CInputEvent) == 0x34);
#endif // FABLE_ENGINE_CINPUTEVENT_H

#if defined(FABLE_RETAIL_PASS31_CINPUTEVENT_COPY_BODY) && !defined(FABLE_RETAIL_PASS31_CINPUTEVENT_COPY_BODY_DEFINED)
#define FABLE_RETAIL_PASS31_CINPUTEVENT_COPY_BODY_DEFINED
inline CInputEvent::CInputEvent(const CInputEvent& e):Data(e.Data),DeviceType(e.DeviceType),DeviceNumber(e.DeviceNumber),Type(e.Type),CurrentTime(e.CurrentTime),StartTime(e.StartTime){}
#endif
