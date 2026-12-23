"""edit.py : ROW_FAULTS_2 (tree root): texts, exception types and constants that differ from retail's; 0x005DA680 without the export order; 0x004FAC70's name"""
import glob,re
R='rebuild/src/compiled/'; I='rebuild/include/engine/'
def row(a): return glob.glob(R+'*/*/*_%s.cpp'%a)[0]
def edit(p,*L):
    t=open(p,encoding='utf-8',newline='').read(); crlf='\r\n' in t; t=t.replace('\r\n','\n')
    for a,b in L: assert t.count(a)==1,(p,t.count(a),a[:90]); t=t.replace(a,b)
    open(p,'w',encoding='utf-8',newline='').write(t.replace('\n','\r\n') if crlf else t)
def cut(p,a,b,new):   # from a up to, not including, b
    t=open(p,encoding='utf-8',newline='').read(); assert t.count(a)==1 and '\r\n' not in t,(p,t.count(a)); i=t.index(a); j=t.index(b,i); open(p,'w',encoding='utf-8',newline='').write(t[:i]+new+t[j:])
# texts
edit(row('00c0e0f0'),('g_pfnAssertHook("Null object pointer")','g_pfnAssertHook("m_pchData != NULL\\n")'))
edit(row('00c48860'),('<< "MESSAGE TEXT" <<','<< "the queue is out of step with the mailbox handler" <<'))
# the two entries for the length codes that do not exist, as in the zlib version retail was built with
edit(row('00c064d0'),('21, 21, 21, 21, 16, 201, 196}','21, 21, 21, 21, 16, 76, 66}'))
# exception types: CGenericException
edit(row('009bfb30'),('struct CD3DFailure { CD3DFailure() {} };','#include "engine/CGenericException.h"     // class CGenericException : CExceptionBase (throw info 0x013692F8)'),('throw CD3DFailure();','throw CGenericException();'))
edit(row('009c0e50'),('struct CCreateDeviceFailed { CCreateDeviceFailed() {} };','#include "engine/CGenericException.h"     // class CGenericException : CExceptionBase (throw info 0x013692F8)'),('throw CCreateDeviceFailed();','throw CGenericException();'))
edit(I+'CGenericException.h',('#ifdef FABLE_RETAIL_CGENERICEXCEPTION_TEXT_CTOR\n','''#ifdef FABLE_RETAIL_CGENERICEXCEPTION_TEXT_CTOR_DECL
    // Opt-in (kit NE3_ROW_FAULTS_2, rows 0x00A44740 / 0x00A447D0): the same constructor, declaration only. Their unit is built without
    // optimisation and calls the copy at 0x004FAC70, which the unit of CWorldMap::GetLevelFilesFromWorldFile 0x00501D30 emits.
    CGenericException(const char* text);                     // 0x004FAC70
#endif
#ifdef FABLE_RETAIL_CGENERICEXCEPTION_TEXT_CTOR
'''))
for a in ('00a44740','00a447d0'):
    p=row(a); t=open(p).read(); i=t.index('struct CFibreException {'); j=t.index('};\n',i)+3
    t=t[:i]+'#define FABLE_RETAIL_CGENERICEXCEPTION_TEXT_CTOR_DECL\n#include "engine/CGenericException.h"      // class CGenericException : CExceptionBase; its constructor 0x004FAC70 ignores the text\n'+t[j:]
    assert t.count('throw CFibreException(')==1; open(p,'w').write(t.replace('throw CFibreException(','throw CGenericException('))
edit(row('00a447d0'),('''the exception's constructor @ 0x004FAC70 (one empty byte, text ignored; catalog label
// "CFourierAnalysis" is a byte-twin)''','''CGenericException::CGenericException(const char*) @ 0x004FAC70 (one empty byte, text
// ignored)'''))
open(row('004fac70'),'w').write('''// CGenericException::CGenericException(const char* text) -- an empty class: the text goes to the empty constructor of CExceptionBase
// Leaf: ??0CGenericException@@QAE@PBD@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004FAC70, 5 bytes (`mov eax,ecx ; ret 4`). Called from 0x00A44794 and 0x00A44818 only
//   (CSuspendableProcessMicrothread's constructor and Restart), each time with a text and before a throw with throw info 0x013692F8 (CGenericException).
// Identity: Ego_r.pdb 0x004CE660 / FableWin.pdb 0x01C7D290 ??0CGenericException@@QAE@PBD@Z. In Ego_r it follows C2DBoxI::ContainsPoint and
//   C2DBoxI::Overlapping, in retail 0x004FAB10 and 0x004FAB40. The label CFourierAnalysis came from a function with the same bytes.
// Body: the inline constructor of engine/CGenericException.h, the one CWorldMap::GetLevelFilesFromWorldFile 0x00501D30 also throws with.
#define FABLE_RETAIL_CWAVELOADER_PASS22_EXCEPTIONS   // CExceptionBase(const char*)
#define FABLE_RETAIL_CGENERICEXCEPTION_TEXT_CTOR
#include "engine/CGenericException.h"

namespace {   // Fidelity: scaffolding, not retail: one use makes this object emit the inline constructor; never called
CGenericException MakeOne(const char* text) { return CGenericException(text); }
}
''')
# exception types: CBBBFileException : CExceptionBase
X='''#define FABLE_RETAIL_CWAVELOADER_PASS22_EXCEPTIONS
#include "engine/CBBBFileException.h"               // class CBBBFileException : CExceptionBase
inline CBBBFileException::CBBBFileException(CCharString message, EFileExceptionType type)
    : CExceptionBase(static_cast<const char*>(message)), Type(type)
{
}

'''
cut(row('009e90c0'),'inline void DebugOutput(const char*) { }','class CMemoryFile {',X)
edit(row('009e90c0'),('throw CBBBFileException(FILE_EXCEPTION_SEEK_PAST_END, message)','throw CBBBFileException(message, CBBBFileException::BAD_SEEK)'))
cut(row('00a5b020'),'inline void ReportFileError(','class CAFile {',X)
edit(row('00a5b020'),('throw CBBBFileException(FILE_EXCEPTION_SEEK_PAST_END, message)','throw CBBBFileException(message, CBBBFileException::BAD_SEEK)'))
cut(row('00a5b370'),'class CBBBFileException {','template <class T> inline const T& Min',X)
edit(row('00a5b370'),('CBBBFileException::NullParameter','CBBBFileException::BAD_PARAMETERS'),('CBBBFileException::ReadPastEnd','CBBBFileException::END_OF_FILE'),('//   Enumerator names of EFileExceptionType are descriptive (no PDB carries them).\n',''))
# 6. CTCWeapon::IncrementNumThingsKilled without the export order, on the shared classes
p=row("005da680")
open(p,'w').write('''// CTCWeapon::IncrementNumThingsKilled(CThing* thing) -- counts a kill of this weapon when the thing is alive and carries type flag 8
// Leaf: ?IncrementNumThingsKilled@CTCWeapon@@QAEXPAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005DA680, length 29 bytes. Leaf function.
// Identity: Ego_r.pdb / FableWin.pdb ?IncrementNumThingsKilled@CTCWeapon@@QAEXPAVCThing@@@Z; called by CThingGameObject::OnHit 0x00839940.
// Members: CThing::Dead (IsDead(), bit 0 of +0x91), CThing::ThingTypeFlags (GetTypeFlags(), +0x6C), CTCWeapon::NumThingsKilled +0x1C.
#define FABLE_RETAIL_CTCWEAPON
#define FABLE_RETAIL_CTCWEAPON_MEMBERS
#define FABLE_RETAIL_CTHINGGAMEOBJECT_ONHIT
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_CTHING
#include "engine/CTCWeapon.h"
#include "engine/CThing.h"

void CTCWeapon::IncrementNumThingsKilled(CThing* thing)
{
    if (thing == 0) return;
    if (thing->IsDead()) return;
    if (!(thing->GetTypeFlags() & 0x8)) return;
    ++NumThingsKilled;
}
''')
# exception type: CChunkedFileException : CExceptionBase, in the shared header of the loader
edit(I+'CChunkedFileLoader.h',('#include "rebuild_abi.h"\nclass CChunkedFileLoader {','''#include "rebuild_abi.h"
#ifdef FABLE_RETAIL_CCHUNKEDFILEEXCEPTION
// Opt-in (kit NE3_ROW_FAULTS_2, row 0x00AA79C0 LoadChunkedFile): Fable.exe throw info 0x01369548 names .?AVCChunkedFileException@@ (size 1)
// and .?AVCExceptionBase@@. FableWin.pdb has only ??0CChunkedFileException@@QAE@PBD@Z; retail's three throw sites copy a 1-byte temporary
// with no constructor call and no text, modelled as the empty default constructor (as engine/CWaveFileException.h).
#include "engine/CExceptionBase.h"
class CChunkedFileException : public CExceptionBase {
public:
    CChunkedFileException() { }
};
#endif
class CChunkedFileLoader {'''))
p=row('00aa79c0'); cut(p,'struct CChunkedFileException { CChunkedFileException() {} };','\n','#define FABLE_RETAIL_CCHUNKEDFILEEXCEPTION\n#define FABLE_RETAIL_CCHUNKEDFILELOADER_LOADCHUNKEDFILE\n#include "engine/CChunkedFileLoader.h"              // CChunkedFileLoader, CChunkedFileException')
cut(p,'class CChunkedFileLoader { public:\n','\nvoid CChunkedFileLoader::LoadChunkedFile(','')
# the constructor of the key redefiner on the shared class, whose bases are retail's
edit(I+'NUISystem_CKeyRedefiner.h',('#include "stlport/fable_containers.h"\nenum EGameAction; ','#include "stlport/fable_containers.h"\n#ifdef FABLE_RETAIL_CKEYREDEFINER_CTOR\n#include "engine/CActionInputControl.h"\n#endif\nenum EGameAction; '),
('''#ifdef FABLE_RETAIL_CKEYREDEFINER_FORWARDS
''','''#ifdef FABLE_RETAIL_CKEYREDEFINER_OVERRIDES
    // Opt-in (kit NE3_ROW_FAULTS_2, row 0x00558540): the slots in which vtables 0x0124ADBC and 0x0124AD98 differ from CClickable's 0x0124BD2C and
    // 0x0124BD08; Ego_r.pdb / FableWin.pdb spellings of the landed rows. Declarations only, no layout change; SetAction is the one new slot.
    virtual void Initialise();                                      //  43 0x00558770
    virtual void ChangeState(unsigned long);                        //  48 0x00557C10
    virtual void ProcessEvent(EEvent);                              //   1 0x00557EB0 (CObserver's table)
    virtual void SetAction(const CActionInputControl&, const CCharString&);   // 150 0x005586A0
protected:
    virtual void OnHovered();                                       // 143 0x00557860
    virtual void OnUnhovered();                                     // 144 0x00557880
    virtual void OnLeftClicked();                                   // 146 0x00557850
    virtual void OnLeftUnclicked();                                 // 147 0x00557AF0
#endif
#ifdef FABLE_RETAIL_CKEYREDEFINER_FORWARDS
'''),('    unsigned char Definition[0x1c];  ','#ifdef FABLE_RETAIL_CKEYREDEFINER_CTOR\n    CActionInputControl Definition;                         // +0x1a4, typed for the constructor 0x00558540 (same 28 bytes)\n#else\n    unsigned char Definition[0x1c];  '),
('KeyboardKey, XboxButton, MouseButton, ControlDirection)\n};','KeyboardKey, XboxButton, MouseButton, ControlDirection)\n#endif\n};'))
open(row('00558540'),'w').write('''// NUISystem::CKeyRedefiner::CKeyRedefiner(long def) -- CClickable(def), no action or key text, an empty action list, sub type 0 and a cleared input definition
// Leaf: ??0CKeyRedefiner@NUISystem@@QAE@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00558540, length 130 bytes (`ret 4`).
// Identity: Ego_r.pdb / FableWin.pdb ??0CKeyRedefiner@NUISystem@@QAE@J@Z; it stores the three vtables 0x0124ADBC (+0x00), 0x0124AD98 (+0x04) and
//   0x0124AD90 (+0x18) of .?AVCKeyRedefiner@NUISystem@@. The manifest's CTCTavernGameCardBase was propagated.
// Bases (type information of Fable.exe): CClickable, CHoverable, CChangingStateComponent, CComponent and CUIInterface at +0x00, CObserver at +0x04,
//   CActionParam at +0x18.
// Callees: NUISystem::CClickable::CClickable(long) @ 0x0055B460, malloc @ 0x00BFEA0E (the action list's 12-byte sentinel node).
// Shape: init list in declaration order with one zero register (edi); the list constructor nulls its head, allocates and self-links the node,
//   then stores it; the input definition's inline constructor clears all seven words.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_DECL_ONLY   // ~_List_base 0x00558AA0 is a row of its own
#define FABLE_RETAIL_CACTIONINPUTCONTROL_DEFAULT_CTOR
#define FABLE_RETAIL_CKEYREDEFINER_CTOR
#define FABLE_RETAIL_CKEYREDEFINER_OVERRIDES
#include "engine/NUISystem_CKeyRedefiner.h"

namespace NUISystem {
CKeyRedefiner::CKeyRedefiner(long def)
    : CClickable(def)
    , PActionText(0)
    , PKeyText(0)
    , SubType(static_cast<EGameActionSubType>(0))
{
}
}
''')
# full leaf lines
edit(row('009c0e50'),('// Leaf: Init\n','// Leaf: ?Init@CDisplayManager@@QAEXABVCDisplayManagerInit@@_N@Z\n'))
edit(row('00a44740'),('// Leaf: ??0CSuspendableProcessMicrothread\n','// Leaf: ??0CSuspendableProcessMicrothread@@QAE@_NJJ@Z\n'))
p=row('00c48860'); t=open(p).read(); i=t.index('\n')+1; open(p,'w').write(t[:i]+'// Leaf: ?Take@CMailbox_00c48860@@QAE?AUCMessage_00c48860@@XZ\n'+t[i:])
# main 2026-12-23: the two slots of the class table 0x0124ADBC whose rows had stand-in names
open(row('0055ad30'),'w').write('''// NUISystem::CClickable::OnRightUnclicked() -- go back to the state saved at the right click, stop observing the right release
// Leaf: ?OnRightUnclicked@CClickable@NUISystem@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0055AD30; vtable slot 149 of NUISystem::CClickable (0x0124BD2C) and of CKeyRedefiner (0x0124ADBC).
// Callees: ChangeState (primary slot 48, +0xc0), CObserver::IgnoreEvent (slot 4 of the CObserver base at +4).
// Names: Ego_r.pdb 0x005D4180 / FableWin.pdb 0x022B9CA0 ?OnRightUnclicked@CClickable@NUISystem@@UAEXXZ. On the shared engine/NUISystem_CClickable.h (kit
//   NE3_ROW_FAULTS_2), as its neighbour OnLeftUnclicked 0x0055ACF0; was a row-local class of the same name outside the namespace.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/NUISystem_CClickable.h"

namespace NUISystem {
void CClickable::OnRightUnclicked()
{
    ChangeState(StateBeforeRightClicked);
    IgnoreEvent(UI_EVENT_RIGHT_MOUSE_RELEASE);
}
}
''')
open(row('0055af30'),'w').write('''// NUISystem::CClickable::OnDeactivate() -- CHoverable::OnDeactivate(), clear the left and right click flags, stop observing the two release events
// Leaf: ?OnDeactivate@CClickable@NUISystem@@MAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0055AF30, length 46 bytes; vtable slot 141 of NUISystem::CClickable (0x0124BD2C) and of CKeyRedefiner
//   (0x0124ADBC).
// Callees: CHoverable::OnDeactivate 0x0055BDE0 (direct base call), CObserver::IgnoreEvent (slot 4 of the CObserver base at +4). The two flags share one
//   `xor al,al`.
// Names: Ego_r.pdb 0x005D4370 / FableWin.pdb 0x022BA360 ?OnDeactivate@CClickable@NUISystem@@MAEXXZ. On the shared engine/NUISystem_CClickable.h (kit
//   NE3_ROW_FAULTS_2); was the row-local model's ?OnDeactivate@CClickable_Retail@@QAEXXZ.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/NUISystem_CClickable.h"

namespace NUISystem {
void CClickable::OnDeactivate()
{
    CHoverable::OnDeactivate();
    WasLeftClicked = false;
    WasRightClicked = false;
    IgnoreEvent(UI_EVENT_LEFT_MOUSE_RELEASE);
    IgnoreEvent(UI_EVENT_RIGHT_MOUSE_RELEASE);
}
}
''')
