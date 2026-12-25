import glob
K='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/in/O_ANIM/'
h=open('rebuild/include/engine/CEnginePrimitiveSimulationInfo.h').read()
a='''class CEnginePrimitiveSimulationInfo : public CIVCountedPointeeBase {
public:
'''; assert h.count(a)==1
open(K+'hdr/CEnginePrimitiveSimulationInfo.h','w').write(h.replace(a,a+'''#ifdef FABLE_RETAIL_CENGINEPRIMITIVESIMULATIONINFO_CTOR_DECL
    // Opt-in (row 0x00B81E00): ??0CEnginePrimitiveSimulationInfo@@QAE@XZ (Ego_r.pdb, FableWin.pdb). The destructor is compiler-made in both PDBs.
    CEnginePrimitiveSimulationInfo();                                    // 0x00B81E00
#endif
'''))
t=open(glob.glob('rebuild/src/compiled/*/*/*_00b81e00.cpp')[0]).read()
i=t.index('class CIVCountedPointeeBase {'); j=t.index('CEnginePrimitiveSimulationInfo::CEnginePrimitiveSimulationInfo()\n{')
t=t[:i]+'''#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE   // the deleting destructor 0x00B84070 calls ~vector 0x00B83DF0
#define FABLE_RETAIL_CENGINEPRIMITIVESIMULATIONINFO_CTOR_DECL
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "engine/CEnginePrimitiveSimulationInfo.h"

'''+t[j:].rstrip()+'''

namespace {
// Scaffolding, not retail: with one expanded use VC7.1 expands the implicit destructor in the deleting destructor 0x00B84070 of the class table too, as Fable.exe has it.
void KillOne(CEnginePrimitiveSimulationInfo* info) { info->CEnginePrimitiveSimulationInfo::~CEnginePrimitiveSimulationInfo(); }
}
'''
open(K+'src/00b81e00.cpp','w').write(t)
open(K+'src/00b84070.cpp','w').write('''// CEnginePrimitiveSimulationInfo's deleting destructor: slot 0 of the class table 0x012A398C.
// Leaf: ??_GCEnginePrimitiveSimulationInfo@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B84070, length 39 bytes (+ int3 padding).
// Evidence: Ego_d.pdb has this name, Ego_r.pdb 0x00A2B320 and FableWin.pdb 0x02D7C6E0 the vector form; the table's type record names the class.
//   The implicit destructor is expanded in it: ~vector 0x00B83DF0 of Simulations (+0x08), then the class table 0x012354D0 of CIVCountedPointeeBase.
// Thin row: the function stands in the unit of 0x00B81E00, which writes the class table; no code of its own here.
#include "../src/compiled/%s"
'''%glob.glob('rebuild/src/compiled/*/*/*_00b81e00.cpp')[0][len('rebuild/src/compiled/'):])
