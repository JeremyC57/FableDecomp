import sys; sys.path.insert(0,'.')
from hd import new,hd; from ed import ed
S='w/06'
hd(S,'engine/NUISystem_CKeyRedefiner.h',
('''// global 0x013B8AC8 (established spelling NUISystem::g_pSelectedKeyRedefiner; the data symbol is in neither PDB name list).
''','''// private static member PActiveRedefiner 0x013B8AC8 (Ego_d.pdb ?PActiveRedefiner@CKeyRedefiner@NUISystem@@0PAV12@A; in the type records of all three).
'''),
('''class CKeyRedefiner;
extern CKeyRedefiner* g_pSelectedKeyRedefiner;              // 0x013B8AC8
class CKeyRedefiner : public CClickable {
public:
''','''class CKeyRedefiner;
class CKeyRedefiner : public CClickable {
    static CKeyRedefiner* PActiveRedefiner;                 // 0x013B8AC8
public:
'''),base='head')
ed(S,'00558540',('g_pSelectedKeyRedefiner','PActiveRedefiner'))
ed(S,'00558660',('g_pSelectedKeyRedefiner','PActiveRedefiner'))
ed(S,'00558b30',('s_pSelected','PActiveRedefiner'))
ed(S,'00557c10',('class CKeyRedefiner : public CClickable { public:','class CKeyRedefiner : public CClickable { static CKeyRedefiner* PActiveRedefiner; public:'),('extern CKeyRedefiner* g_pSelectedKeyRedefiner;   // 0x013B8AC8\n',''),('g_pSelectedKeyRedefiner','PActiveRedefiner'))
ed(S,'00689df0',('    static CKeyRedefiner* s_pSelected;             // 0x013B8AC8 ?s_pSelected@CKeyRedefiner@NUISystem@@2PAV12@A\n','''    static bool __fastcall IsRedefinerActive() { return PActiveRedefiner != 0; }   // FableWin.pdb ?IsRedefinerActive@CKeyRedefiner@NUISystem@@SI_NXZ, inline in retail
private:
    static CKeyRedefiner* PActiveRedefiner;        // 0x013B8AC8 (Ego_d.pdb: private)
'''),('''struct CMemoryBuffer {
    void Copy(unsigned long length, const void* data);   // 0x009F1760
};
class CGameEvent : public CMemoryBuffer { public:
''','''class CGameEvent { public:
    void AddData(long length, const void* data);   // 0x009F1760
'''),('Copy(sizeof(value), &value)','AddData(sizeof(value), &value)'),('NUISystem::CKeyRedefiner::s_pSelected','NUISystem::CKeyRedefiner::IsRedefinerActive()'))
ed(S,'00557eb0',('#include "engine/CInputEvent.h"                    // enum EInputKey (Ego_r.pdb)\n','#include "engine/CInputEvent.h"                    // enum EInputKey (Ego_r.pdb)\n#define FABLE_RETAIL_C2DVECTOR\n#define FABLE_RETAIL_CACTIONINPUTCONTROL_DEFAULT_CTOR\n#include "engine/CActionInputControl.h"\nextern bool GDisableCapsLock;                      // 0x013B864F ?GDisableCapsLock@@3_NA (Ego_d.pdb)\n'),
('''struct C2DVector {
    float X, Y;
    C2DVector() : X(0), Y(0) {}
};
struct CActionInputControl {
    long      GameAction;                          // +0x00
    long      ControllerType;                      // +0x04
    long      KeyboardKey;                         // +0x08
    long      XboxButton;                          // +0x0c
    long      MouseButton;                         // +0x10
    C2DVector ControlDirection;                    // +0x14
    CActionInputControl() : GameAction(0), ControllerType(0), KeyboardKey(0), XboxButton(0), MouseButton(0) {}
};
''',''),('''    static CKeyRedefiner* s_pSelected;             // 0x013B8AC8
''','''    private:
    static CKeyRedefiner* PActiveRedefiner;        // 0x013B8AC8
'''),('s_pSelected','PActiveRedefiner'),('''    void Redefine(const CActionInputControl& control, bool notify);   // 0x00557D20
    private:
''','''    private:
    void Redefine(const CActionInputControl& control, bool notify);   // 0x00557D20
'''),('extern unsigned char g_KeyRedefinerFlag;           // 0x013B864F\n',''),('g_KeyRedefinerFlag == 0','!GDisableCapsLock'),
('control.GameAction = Actions->_M_next->_M_data','control.GameAction = (EGameAction)Actions->_M_next->_M_data'))
ed(S,'00557eb0',('#define FABLE_RETAIL_CACTIONINPUTCONTROL_DEFAULT_CTOR\n','#define FABLE_RETAIL_CACTIONINPUTCONTROL_DEFAULT_CTOR\n#define FABLE_RETAIL_ACTION_NAME_PASS33            // the enumerators of EControllerType and EMouseButtonControl\n'),
('control.ControllerType = 0;','control.ControllerType = CONTROLLER_NONE;'),('control.ControllerType = 2;','control.ControllerType = CONTROLLER_KEYBOARD;'),('control.KeyboardKey = key;','control.KeyboardKey = (EInputKey)key;'),
('control.ControllerType = 3;','control.ControllerType = CONTROLLER_MOUSE;'),('MouseButton = 1;','MouseButton = MOUSE_BUTTON_LEFT_CONTROL;'),('MouseButton = 2;','MouseButton = MOUSE_BUTTON_RIGHT_CONTROL;'),('MouseButton = 3;','MouseButton = MOUSE_BUTTON_MIDDLE_CONTROL;'),
('MouseButton = 8;','MouseButton = MOUSE_BUTTON_4_CONTROL;'),('MouseButton = 9;','MouseButton = MOUSE_BUTTON_5_CONTROL;'),('MouseButton = 0xa;','MouseButton = MOUSE_BUTTON_6_CONTROL;'),('MouseButton = 0xb;','MouseButton = MOUSE_BUTTON_7_CONTROL;'),('MouseButton = 0xc;','MouseButton = MOUSE_BUTTON_8_CONTROL;'),base='stage')
ed(S,'00557d20',('// Leaf: ?Redefine@CKeyRedefiner@NUISystem@@QAEXABUCActionInputControl@2@_N@Z\n// Leaf: Redefine\n','// Leaf: ?Redefine@CKeyRedefiner@NUISystem@@AAEXABVCActionInputControl@@_N@Z\n'),
('''CUserProfileManager::RedefineControlPassive(CActionInputControl*, CActionInputControl*,
//   long)''','''CUserProfileManager::RedefineControlPassive(const CActionInputControl&, const CActionInputControl&,
//   long)'''),
('#include "engine/CASoundManager.h"                  // PSoundManager 0x013B8394 (global, outside NUISystem)\n','#include "engine/CASoundManager.h"                  // PSoundManager 0x013B8394 (global, outside NUISystem)\n#define FABLE_RETAIL_CUSERPROFILEMANAGER_PASSIVEINPUTS\n#define FABLE_RETAIL_ACTION_NAME_PASS33             // the enumerators of EControllerType\n#include "engine/CUserProfileManager.h"\n'),
('''struct C2DVector {
    float X, Y;
    C2DVector(const C2DVector& v) : X(v.X), Y(v.Y) { }
};
struct CActionInputControl {
    long      GameAction;                          // +0x00
    long      ControllerType;                      // +0x04
    long      KeyboardKey;                         // +0x08
    long      XboxButton;                          // +0x0c
    long      MouseButton;                         // +0x10
    C2DVector ControlDirection;                    // +0x14
};
struct CUserProfileManager {
    void RedefineControlPassive(CActionInputControl* control, CActionInputControl* previous, long subType);   // 0x00407CD0
};
} class CUserProfileManager : public NUISystem::CUserProfileManager { public: static CUserProfileManager& __fastcall Get(); }; namespace NUISystem {   // 0x0040D2A0 ?Get@CUserProfileManager@@SIAAV1@XZ
''',''),('    void Redefine(const CActionInputControl& control, bool notify);\n','private:\n    void Redefine(const CActionInputControl& control, bool notify);\n'),
('case 1:','case CONTROLLER_XBOX_PAD:'),('case 2:','case CONTROLLER_KEYBOARD:'),('case 3:','case CONTROLLER_MOUSE:'),
('current.GameAction = node->_M_data','current.GameAction = (EGameAction)node->_M_data'),('current.GameAction = Actions->_M_next->_M_data','current.GameAction = (EGameAction)Actions->_M_next->_M_data'),('RedefineControlPassive(&current, &previous, index)','RedefineControlPassive(current, previous, index)'))

C='rebuild/src/compiled'
ed(S,'005580b0',('// CKeyRedefiner::Clear','// NUISystem::CKeyRedefiner::Clear'),base='stage') if 0 else None
