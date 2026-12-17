# ed19c.py : P4B_R18C hand edits (caller binders, 00b83c30 pointee); run at the worktree root after prep
import re
def sub(p, old, new, cnt=1):
    p = 'rebuild/src/compiled/' + p; t = open(p, encoding='utf-8').read()
    assert t.count(old) == cnt, (p, old[:60], t.count(old)); open(p, 'w', encoding='utf-8').write(t.replace(old, new))
# 0x0045BCF2 -> 0x0045BCC1 std::__uninitialized_copy<const unsigned long*, unsigned long*>(..., const __true_type&)
sub('00/45/global_CActiveFileAllocateAndCopy_0045bcf2.cpp',
    'void* __fastcall CActiveFile_CopyRange(int first, int last, void* destination, const void* tag);\n',
    '// Callee 0x0045BCC1: STLport 4.6 std::__uninitialized_copy<const unsigned long*, unsigned long*>(..., const __true_type&) (__fastcall;\n'
    '//   the landed row 0x0045BC09 binds the same spelling); the tag reference is the byte at &elementCount + 3.\n'
    'namespace std {\nstruct __true_type { };\ntemplate <class _InputIter, class _ForwardIter>\n'
    '_ForwardIter __fastcall __uninitialized_copy(_InputIter __first, _InputIter __last, _ForwardIter __result, const __true_type&);\n}\n')
sub('00/45/global_CActiveFileAllocateAndCopy_0045bcf2.cpp',
    '    CActiveFile_CopyRange(first, last, buffer, (const char*)&elementCount + 3);\n',
    '    std::__uninitialized_copy((const unsigned long*)first, (const unsigned long*)last, (unsigned long*)buffer,\n'
    '                              *(const std::__true_type*)((const char*)&elementCount + 3));\n')
# 0x00462F50 -> 0x00462F1F std::__uninitialized_copy<const bool*, bool*>(..., const __true_type&)
sub('00/46/global_AllocateTypechar_00462f50.cpp',
    'extern void FABLE_FASTCALL fable_init_462f50(void* p2, void* p3, void* mem, char* localByte);\n',
    '// Callee 0x00462F1F: STLport 4.6 std::__uninitialized_copy<const bool*, bool*>(..., const __true_type&) (__fastcall; the landed\n'
    '//   row 0x00462E78 binds the same spelling); the tag reference is the address of the uninitialised local byte.\n'
    'namespace std {\nstruct __true_type { };\ntemplate <class _InputIter, class _ForwardIter>\n'
    '_ForwardIter FABLE_FASTCALL __uninitialized_copy(_InputIter __first, _InputIter __last, _ForwardIter __result, const __true_type&);\n}\n')
sub('00/46/global_AllocateTypechar_00462f50.cpp',
    '    fable_init_462f50(p2, p3, mem, &localByte);\n',
    '    std::__uninitialized_copy((const bool*)p2, (const bool*)p3, (bool*)mem, *(const std::__true_type*)&localByte);\n')
# 0x00B83C30: pointee CUnprovenPointee_00b83c30 -> CEngineSimulationBase (its caller 0x00B83E70's proven element; 0x00B82DF0's binder)
p = 'rebuild/src/compiled/00/b8/stdvector_Minsertoverflow_00b83c30.cpp'; t = open(p, encoding='utf-8').read()
t = t.replace('class CUnprovenPointee_00b83c30;                    // descriptive: pointee type unproven\n', 'class CEngineSimulationBase;\n')
t = t.replace('// Identity: element `CCountedPointer<CUnprovenPointee_00b83c30>` (descriptive: the pointee is a placeholder); evidence: its only caller is the fill insert 0x00B83E70',
              '// Identity: element `CCountedPointer<CEngineSimulationBase>`: its only caller is the fill insert 0x00B83E70 (proven: Ego_r.pdb\n'
              '//   CEnginePrimitiveSimulationInfo::Simulations, CArray<CCountedPointer<CEngineSimulationBase> >), which binds this body with that element')
t = t.replace('CUnprovenPointee_00b83c30', 'CEngineSimulationBase'); assert 'Unproven' not in t
open(p, 'w', encoding='utf-8').write(t)
# tests
def subt(p, old, new):
    p = 'rebuild/tests/' + p; t = open(p, encoding='utf-8').read()
    assert t.count(old) == 1, (p, old[:60]); open(p, 'w', encoding='utf-8').write(t.replace(old, new))
subt('00/46/global_AllocateTypechar_00462f50_test.cpp',
     'void FABLE_FASTCALL fable_init_462f50(void* p2, void* p3, void* mem, char* localByte)\n{\n    (void)localByte; g_initP2 = p2; g_initP3 = p3; g_initMem = mem; ++g_initCalls;\n}\n',
     '// The callee is STLport std::__uninitialized_copy<const bool*, bool*>(..., const __true_type&) (0x00462F1F): the test supplies it.\n'
     'namespace std {\nstruct __true_type { };\ntemplate <class _InputIter, class _ForwardIter>\n'
     '_ForwardIter FABLE_FASTCALL __uninitialized_copy(_InputIter __first, _InputIter __last, _ForwardIter __result, const __true_type&);\n'
     'template <> bool* FABLE_FASTCALL __uninitialized_copy<const bool*, bool*>(const bool* p2, const bool* p3, bool* mem, const __true_type&)\n'
     '{\n    g_initP2 = (void*)p2; g_initP3 = (void*)p3; g_initMem = mem; ++g_initCalls; return mem;\n}\n}\n')
p = 'rebuild/tests/00/b8/stdvector_Minsertoverflow_00b83c30_test.cpp'; t = open(p, encoding='utf-8').read()
open(p, 'w', encoding='utf-8').write(t.replace('CUnprovenPointee_00b83c30', 'CEngineSimulationBase'))
# strict-leaf: 0x00462F50 has no Leaf line (the catalog name is not its symbol); added after the gate's first round (stage edited in place)
sub('00/46/global_AllocateTypechar_00462f50.cpp', '#pragma optimize("s",on)\n#include "rebuild_abi.h"\n', '#pragma optimize("s",on)\n// Leaf: _AllocateType_char_462f50@12\n#include "rebuild_abi.h"\n')
