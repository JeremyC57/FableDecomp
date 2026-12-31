# last: comments that name a function or a name's standing wrongly
import sys; sys.path.insert(0,'.')
from ed import ed
S='w/06'
ed(S,'00408820',('(the disable-caps-lock option; DESCRIPTIVE,\n//   the spelling of the landed NUISystem::CKeyRedefiner::ProcessEvent 0x00557EB0; no PDB data name), CMainGameComponent\n//   0x013B86A0','(the disable-caps-lock option;\n//   Ego_d.pdb ?GDisableCapsLock@@3_NA), CMainGameComponent 0x013B86A0'),('// 0x013B864F (descriptive)','// 0x013B864F ?GDisableCapsLock@@3_NA (Ego_d.pdb)'),base='stage')
ed(S,'0045cde2',('the grow arm of CAppearanceModifierGraphics::operator= 0x0045CC79',"the grow arm of the same vector's operator= 0x0045CC79"),base='stage')
ed(S,'0045cde2',('#include "fable_compiler.h"\n','#pragma optimize("s", on)\n#include "fable_compiler.h"\n'),('The same template function as row 0x00433040.\n','The same template function as row 0x00433040.\n// Size mode: 0x0045CDE2 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).\n'),base='stage')
