import sys; sys.path.insert(0,'.')
from hd import new,hd; from ed import ed
S='w/06'
MAPINC='''#include "engine/EGameAction.h"
#include "engine/CCountedPointer.h"
class CInputTypeBase;
#define FABLE_RETAIL_CVECTORMAP_UPPERBOUND
#include "engine/CVectorMap.h"
typedef CVectorMap<EGameAction, CCountedPointer<const CInputTypeBase> > CControlsMap;   // CGamePlayerInterface::Controls
typedef std::pair<EGameAction, CCountedPointer<const CInputTypeBase> > CControlsEntry;  // its entries, 12 bytes
'''
ed(S,'00445bd0',('#include "engine/CCountedPointer.h"\n','#include "engine/CCountedPointer.h"\n#define FABLE_RETAIL_CVECTORMAP_UPPERBOUND\n#include "engine/CVectorMap.h"\n'),
('''struct CControlsEntry {                                  // std::pair<EGameAction, CCountedPointer<const CInputTypeBase> >
    EGameAction                             first;
    CCountedPointer<const CInputTypeBase>   second;
};
class CControlsMap {                                     // CVectorMap<EGameAction, CCountedPointer<const CInputTypeBase>, ...>
public:
    CControlsEntry* First;
    CControlsEntry* Last;
    CControlsEntry* EndOfStorage;
    const CControlsEntry* LowerBound(const EGameAction& key) const;   // 0x00447C80
    const CControlsEntry* UpperBound(const EGameAction& key) const;   // 0x00447CE0
};
''','''typedef CVectorMap<EGameAction, CCountedPointer<const CInputTypeBase> > CControlsMap;      // LowerBound 0x00447C80, UpperBound 0x00447CE0
typedef std::pair<EGameAction, CCountedPointer<const CInputTypeBase> > CControlsEntry;
'''))
ed(S,'00445c30',('''struct SCountBlock;
struct CCountedPointer_InputType {
    CInputTypeBase* m_pObject;              // +0
    SCountBlock*    m_pCount;               // +4
    CInputTypeBase* operator->() const { return m_pObject; }
};

struct SControlEntry {                      // pair<EGameAction, CCountedPointer<const CInputTypeBase> >
    long                      first;        // +0x00
    CCountedPointer_InputType second;       // +0x04
};

struct CControlsMap {                       // CVectorMap<EGameAction, CCountedPointer<const CInputTypeBase>, ...>
    unsigned char _body[0x14];
    SControlEntry* UpperBound(const long* key);   // 0x00447CE0
    SControlEntry* LowerBound(const long* key);   // 0x00447C80
};
''','''#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_CVECTORMAP_UPPERBOUND
#include "engine/CVectorMap.h"
typedef CVectorMap<EGameAction, CCountedPointer<const CInputTypeBase> > CControlsMap;      // LowerBound 0x00447C80, UpperBound 0x00447CE0
typedef std::pair<EGameAction, CCountedPointer<const CInputTypeBase> > CControlsEntry;
'''),('virtual bool RecognisesEvent(const CInputEvent& event); ','virtual bool RecognisesEvent(const CInputEvent& event) const; '),('virtual C2DVector GetMovement(const CInputEvent& event); ','virtual C2DVector GetMovement(const CInputEvent& event) const; '),
('''    CControlsMap& controls = const_cast<CControlsMap&>(Controls);
    SControlEntry* end = controls.UpperBound((const long*)&action);
    for (SControlEntry* it = controls.LowerBound((const long*)&action); it != end; ++it) {
        CInputTypeBase* inputType = it->second.m_pObject;
''','''    const CControlsEntry* end = Controls.UpperBound(action);
    for (const CControlsEntry* it = Controls.LowerBound(action); it != end; ++it) {
        const CInputTypeBase* inputType = it->second.Data;
'''))
ed(S,'00446be0',('#define FABLE_RETAIL_CDISKFILEWIN32\n','#define FABLE_RETAIL_CDISKFILEWIN32\n#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL   // std::__destroy_aux 0x00448860 (the pointers), 0x004488B0 (the pairs)\n'),('class CInputTypeBase;\n#include "engine/CCountedPointer.h"\nstruct SControlEntry { long Action; CCountedPointer<CInputTypeBase> Input; };','''class CInputTypeBase;
#include "engine/EGameAction.h"
#include "engine/CCountedPointer.h"
typedef std::pair<EGameAction, CCountedPointer<const CInputTypeBase> > CControlsEntry;'''),
('''struct SNonscalarPtrIteratorTag { SNonscalarPtrIteratorTag() { } };
void __fastcall DestroyRange(CCountedPointer<CInputTypeBase>* first, CCountedPointer<CInputTypeBase>* last, const SNonscalarPtrIteratorTag& tag);   // 0x00448860
void __fastcall DestroyRange(SControlEntry* first, SControlEntry* last, const SNonscalarPtrIteratorTag& tag);                                     // 0x004488B0

''',''),('DestroyRange(_M_start, _M_finish, SNonscalarPtrIteratorTag())','std::__destroy_aux(_M_start, _M_finish, std::__false_type())'),('CRetailVector<SControlEntry>','CRetailVector<CControlsEntry>'),('CCountedPointer<CInputTypeBase>','CCountedPointer<const CInputTypeBase>'))
new(S,'0043f450','''// CEnginePrimitiveHandle::CEnginePrimitiveHandle(const CEnginePrimitiveHandle& other) -- share the other handle's primitive and count the new reference
// Leaf: ??0CEnginePrimitiveHandle@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0043F450, thiscall, `ret 4`.
// Name: all three PDB name sets. The class table it stores is ??_7CEnginePrimitiveHandle@@6B@ 0x0122F598.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_COPY_DECL
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#include "engine/CEnginePrimitiveHandle.h"
CEnginePrimitiveHandle::CEnginePrimitiveHandle(const CEnginePrimitiveHandle& other) : CBaseClass(other), Data(other.Data) { }

namespace {
// Fidelity: scaffolding, not retail. With this use VC7.1 expands Clear and ~CIVCountedPointer in the deleting destructor beside the class table, as in 0x0041C500.
void UseHandle() { CEnginePrimitiveHandle handle; }
}
''')

for r,ty,inc in(('0043fdc0','CSubtitleRenderer::CSetTextInfo','#define FABLE_RETAIL_CCHARSTRING\n#define FABLE_RETAIL_CWIDESTRING\n#include "fable_string.h"\n#define FABLE_RETAIL_CSUBTITLERENDERER_SETTEXTINFO\n#include "engine/CSubtitleRenderer.h"\n'),('0043fe80','std::pair<CCharString, long>','class CCharString;\nnamespace std { template <class T1, class T2> struct pair; }\n')):
    rel='Release' if r=='0043fdc0' else 'Release_0043f560'
    ed(S,r,('struct T {\n',inc+"""struct T;
namespace std {
template <class V> class allocator;
template <class V, class A> class _Deque_base {      // STLport
    friend struct T;
protected:
    void _M_destroy_nodes(V** first, V** last);      // %s
};
}
struct T {
"""%('0x0043F510' if r=='0043fdc0' else '0x0043F560')),('    void %s(void* a, void* b);\n'%rel,''),('this->%s(this->mC, this->m1C + 4);'%rel,'((std::_Deque_base<%s, std::allocator<%s > >*)this)->_M_destroy_nodes((%s**)this->mC, (%s**)(this->m1C + 4));'%(ty,ty,ty,ty)))
for r in('00440ee0','00442310'):
    ed(S,r,('extern "C" void __cdecl free(void*);\n',"""#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_GUIMODE
#define FABLE_RETAIL_NPLAYERGUI_CSTATBAR_CHANGE_TEXT_PASS23
#define FABLE_RETAIL_NPLAYERGUI_CSTATBAR_CHANGETEXT_CTOR_DECL
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "fable_string.h"
#include "engine/CRGBColour.h"
#include "engine/NPlayerGui_CStatBar.h"
extern "C" void __cdecl free(void*);
"""),('    void clear();                                    // 0x004407B0 (_List_base::clear, out of line)\n',''),('    clear();\n','    ((_List_base<NPlayerGui::CStatBar::CChangeText, allocator<NPlayerGui::CStatBar::CChangeText> >*)this)->clear();   // 0x004407B0\n'))
ed(S,'004364c0',('?GetScreenFadeOutAlpha@CDisplayEngine_Methods@@','?GetScreenFadeOutAlpha@CDisplayEngine@@'),('#define FABLE_RETAIL_CDISPLAYENGINE_SCREENFADEOUT\n','#define FABLE_RETAIL_CDISPLAYENGINE_SCREENFADEOUT\n#define FABLE_RETAIL_CDISPLAYENGINE_GETSCREENFADEOUTALPHA\n'),('''struct CDisplayEngine_Methods : CDisplayEngine {
    unsigned char GetScreenFadeOutAlpha() const;
};

''',''),('CDisplayEngine_Methods::','CDisplayEngine::'))
ed(S,'00463bff',('''    void Transfer(std::vector<EWeaponClass >& value);            // 0x00463F3C
    void Transfer(CHeroAbilityStatPackage& value);               // 0x00463CA6
''','''    template <class T> void TransferVector(std::vector<T>& value);            // 0x00463F3C for EWeaponClass
    template <class T, class K> void TransferMap(std::map<K, T>& value);      // 0x00463CA6 for <long, EHeroTrainableStatType>
'''),('Transfer(ValidWeaponClasses)','TransferVector(ValidWeaponClasses)'),('Transfer(StatsNeeded)','TransferMap(StatsNeeded.StatThresholds)'))
G=('template <class T>\nvoid __fastcall GFSerialiseVectorBinaryIn(CMemoryDataInputStreamReader& stream, std::vector<T>& out)\n{\n','template <class T>\nvoid __fastcall GFSerialiseVectorBinaryIn(CMemoryDataInputStream& input, std::vector<T>& out)\n{\n    CMemoryDataInputStreamReader& stream = static_cast<CMemoryDataInputStreamReader&>(input);\n')
ed(S,'00465852',('AAUCMemoryDataInputStreamReader@@AAV?$vector@VCDefString@@@std@@@Z','AAVCMemoryDataInputStream@@AAV?$vector@VCDefString@@V?$allocator@VCDefString@@@std@@@std@@@Z'),('template <class _Tp> class vector {\n','template <class _Tp> class allocator { };\ntemplate <class _Tp, class _Alloc = allocator<_Tp> > class vector {\n'),
('void TransferBinaryIn(CMemoryDataInputStreamReader& stream);','void TransferBinaryIn(CDataInputStream& stream);'),('value->TransferBinaryIn(*stream)','value->TransferBinaryIn(*(CDataInputStream*)stream)'),G,('GFSerialiseVectorBinaryIn<CDefString>(CMemoryDataInputStreamReader& stream','GFSerialiseVectorBinaryIn<CDefString>(CMemoryDataInputStream& input'))
ed(S,'00468f15',('// Leaf: GFSerialiseVectorBinaryIn\n','// Leaf: ??$GFSerialiseVectorBinaryIn@VCRGBColour@@@@YIXAAVCMemoryDataInputStream@@AAV?$vector@VCRGBColour@@V?$allocator@VCRGBColour@@@std@@@std@@@Z\n'),
('template <class T> class vector {\n','template <class T> class allocator { };\ntemplate <class T, class A = allocator<T> > class vector {\n'),G,('GFSerialiseVectorBinaryIn<CRGBColour>(CMemoryDataInputStreamReader& stream','GFSerialiseVectorBinaryIn<CRGBColour>(CMemoryDataInputStream& input'))
ed(S,'00465e44',('template <class V> struct _Rb_tree_iterator {','template <class V> struct _Const_traits;\ntemplate <class V, class Traits> struct _Rb_tree_iterator {'),('template <class T> struct allocator {','template <class T> class allocator { public:'),('_Rb_tree_iterator<EWeaponClass>','_Rb_tree_iterator<EWeaponClass, _Const_traits<EWeaponClass> >'))

ALV='template <class _Tp> class allocator { };\ntemplate <class _Tp, class _Alloc = allocator<_Tp> > class vector {\n'
for r,c in(('0046ad59','CSoundBankEntry'),('0046c022','CReverbEnvironmentEntry')):
    ed(S,r,('%s* __fastcall uninitialized_fill_n(%s* first, unsigned int n, const %s& x);'%(c,c,c),'template <class _ForwardIter, class _Size, class _Tp> _ForwardIter __fastcall uninitialized_fill_n(_ForwardIter first, _Size n, const _Tp& x);'),
    ('template <class _Tp> class vector {\n',ALV),('template <class _Tp>\nvoid vector<_Tp>::','template <class _Tp, class _Alloc>\nvoid vector<_Tp, _Alloc>::'),
    ('    void _M_insert_overflow(','protected:\n    void _M_insert_overflow('),('    void _M_fill_insert(pointer','public:\n    void _M_fill_insert(pointer'))

ed(S,'0046c294',('Callee: 0x0046C2A4 (the Objects vector\'s transfer; split_unknown stand-in, kept under HEAD\'s spelling ?Xfer_0046c2a4@CPersistContext@@QAEXPAX@Z','Callee: 0x0046C2A4 (the Objects vector\'s transfer, CPersistContext::TransferVector<CObjectFamilyEntry>'),
('class CPersistContext { public: void Xfer_0046c2a4(void* sub); };','class CPersistContext { public: template <class T> void TransferVector(std::vector<T>& value); };   // 0x0046C2A4 for CObjectFamilyEntry'),('ctx.Xfer_0046c2a4(&Objects)','ctx.TransferVector(Objects)'))
ed(S,'0046c31c',('// Leaf: GFSerialiseVectorBinaryIn\n','// Leaf: ??$GFSerialiseVectorBinaryIn@VCObjectFamilyEntry@@@@YIXAAVCMemoryDataInputStream@@AAV?$vector@VCObjectFamilyEntry@@V?$allocator@VCObjectFamilyEntry@@@std@@@std@@@Z\n'),
('template <class T> class vector {\n','template <class T> class allocator { };\ntemplate <class T, class A = allocator<T> > class vector {\n'),
('void TransferBinaryIn(CMemoryDataInputStreamReader& stream, CObjectFamilyEntry* out) const;','void TransferBinaryIn(CMemoryDataInputStream& stream, CObjectFamilyEntry& out);'),('traits.TransferBinaryIn(stream, &out[i])','traits.TransferBinaryIn(stream, out[i])'),
G,('GFSerialiseVectorBinaryIn<CObjectFamilyEntry>(CMemoryDataInputStreamReader& stream','GFSerialiseVectorBinaryIn<CObjectFamilyEntry>(CMemoryDataInputStream& input'))
ed(S,'0046c3b9',('@@QAEXPAVCDataInputStream@@PAVCObjectFamilyEntry@@@Z','@@QAEXAAVCMemoryDataInputStream@@AAVCObjectFamilyEntry@@@Z'),('TransferBinaryIn(CDataInputStream*, CObjectFamilyEntry*)','TransferBinaryIn(CMemoryDataInputStream&, CObjectFamilyEntry&)'),
('TransferBinaryIn(CDataInputStream* stream, CObjectFamilyEntry* value)','TransferBinaryIn(CMemoryDataInputStream& stream, CObjectFamilyEntry& value)'),
('*(CMemoryDataInputStream*)stream, value->Object','stream, value.Object'),('value->Probability = (long)((CDataInputStreamReader*)stream)->ReadFloat()','value.Probability = (long)((CDataInputStreamReader*)(CDataInputStream*)&stream)->ReadFloat()'))
ed(S,'0046c6f0',('    template <class T> void Transfer(T& value);            // enum / container instances in this TU\n','    template <class T> void Transfer(T& value);            // enum instances in this TU\n    template <class T> void TransferVector(std::vector<T>& value);   // 0x0046CA94 for EActionRegisteredType\n'),('context.Transfer(ActionList)','context.TransferVector(ActionList)'))
ed(S,'0046aecc',('// Leaf: ?_M_insert_overflow@?$vector@VCSoundBankEntry@@\n','// Leaf: ?_M_insert_overflow@?$vector@VCSoundBankEntry@@V?$allocator@VCSoundBankEntry@@@std@@@std@@IAEXPAVCSoundBankEntry@@ABV3@ABU__false_type@2@I_N@Z\n'),
('template <class T> class vector {\n','template <class T> class allocator { };\ntemplate <class T, class A = allocator<T> > class vector {\n'),('template <class T> void vector<T>::_M','template <class T, class A> void vector<T, A>::_M'))

new(S,'0046c2d2','''// GFSerialiseVectorBinaryOut<CObjectFamilyEntry>(CDataOutputStream& stream, std::vector<CObjectFamilyEntry>& entries) -- write the count, then the object index and the probability (as a float) of every entry
// Leaf: ??$GFSerialiseVectorBinaryOut@VCObjectFamilyEntry@@@@YIXAAVCDataOutputStream@@AAV?$vector@VCObjectFamilyEntry@@V?$allocator@VCObjectFamilyEntry@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046C2D2, __fastcall.
// Name: all three PDB name sets. Its only caller is the save branch of CPersistContext::TransferVector<CObjectFamilyEntry> 0x0046C2A4.
#pragma optimize("s",on)
class CDataOutputStream { public: void WriteSLONG(long); void WriteFloat(float); };

class CObjectFamilyEntry { public:
    long Object;            // +0x00
    long Probability;       // +0x04, written as a float
};

namespace std {
template <class T> class allocator { };
template <class T, class A = allocator<T> > class vector { public:   // STLport, 12 bytes
    T* _M_start;            // +0x00
    T* _M_finish;           // +0x04
    T* _M_end_of_storage;   // +0x08
};
}

template <class T> void __fastcall GFSerialiseVectorBinaryOut(CDataOutputStream& stream, std::vector<T>& entries);
template <> void __fastcall GFSerialiseVectorBinaryOut<CObjectFamilyEntry>(CDataOutputStream& stream, std::vector<CObjectFamilyEntry>& entries)
{
    long count = entries._M_finish - entries._M_start;
    stream.WriteSLONG(count);
    for (long i = 0; i < count; ++i) {
        CObjectFamilyEntry* entry = entries._M_start + i;
        stream.WriteSLONG(entry->Object);
        stream.WriteFloat((float)entry->Probability);
    }
}
''')
