exec(open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_NAVTAB_1/gen.py').read().split("BASE=(")[0])
P=('CCHARSTRING','CWIDESTRING','CCOUNTEDPOINTER','CTEXTURE','STLP_VECTOR','CAPROGRESSDISPLAY')
I='''#include "fable_string.h"
#include "engine/CProgressDisplay.h"

'''
w('00499ce0',cm('00499ce0')+D(*P)+I+body('00499ce0','CProgressDisplay::CProgressDisplay()') if 0 else cm('00499ce0')+D(*P)+I+head('00499ce0')[1][head('00499ce0')[1].rindex('\nCProgressDisplay::CProgressDisplay()')+1:].rstrip()+'\n')
w('00499fb0',cm('00499fb0')+D(*P)+I+head('00499fb0')[1][head('00499fb0')[1].rindex('\nCProgressDisplay::~CProgressDisplay()')+1:].rstrip()+'\n')
w('0049b460','''// CProgressDisplay::IsActive() const -- whether the display is initialised
// Leaf: ?IsActive@CProgressDisplay@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0049B460, slot 6 of the class table 0x012388B4.
// Both PDBs have the name (progress_debug_display.obj).
'''+D(*P)+I+'''bool CProgressDisplay::IsActive() const
{
    return Initialised;
}
''')
from glob import glob
def nm(a): return head(a)[0].replace('rebuild/','')
def thin(a,p,leaf,title,why):
    w(a,'// %s\n// Leaf: %s\n// Retail: Fable.exe (TLC, VC7.1) function @ 0x%s.\n%s#include "../%s"\n'%(title,leaf,a.upper(),''.join('// %s\n'%x for x in why),nm(p)))
G='`scalar deleting destructor\'(unsigned int)'
LST="V?$list@VCNavRegion@@V?$allocator@VCNavRegion@@@std@@@std@@"
U=['Thin row: the constructors of the node classes stand in one file, where each of them expands the constructor of the base class 0x00A76370.']
thin('00a76580','00a76370','??0CNavQuadTreeNode@@QAE@ABVC2DVector@@EEAAVCAFile@@@Z','CNavQuadTreeNode::CNavQuadTreeNode(const C2DVector&, unsigned char, unsigned char, CAFile&) -- load four child pointers and initialise a navigation node',['The file reads are the virtual slot 3 of CAFile, `Read`; each call fills one child pointer through its local.']+U)
thin('00a768c0','00a76370','??0CNavBlockedQuadTreeNode@@QAE@EE@Z','CNavBlockedQuadTreeNode::CNavBlockedQuadTreeNode(unsigned char, unsigned char) -- a blocked node at (-1.0f, -1.0f)',['Name: Ego_r.pdb and FableWin.pdb. Class table 0x0129DD3C.']+U)
thin('00a772d0','00a76370','??0CNavNavigableLeafNode@@QAE@ABVC2DVector@@EEAAVCAFile@@AB'+LST+'_N@Z','CNavNavigableLeafNode::CNavNavigableLeafNode(const C2DVector&, unsigned char, unsigned char, CAFile&, const std::list<CNavRegion>&, bool) -- load a navigable leaf node with its region, cost and neighbours',['Name: Ego_r.pdb and FableWin.pdb. Class table 0x0129DDA4.','Callees: CBaseClassNonCopyable() 0x0099A2F0, CAFile slot 3 `Read`, CSmallVector<const CANavQuadTreeNode*, 8>::resize 0x00A7DB10.','Shape: the fill value of the resize and each neighbour index use the stack slot of the dead second argument.']+U)
thin('00a19c00','00a76370','??_GCANavQuadTreeNode@@UAEPAXI@Z','CANavQuadTreeNode::'+G,['Slot 0 of the class table 0x0129CBBC.','Thin row: the compiler writes it beside the class table, in the file of the constructor 0x00A76370.'])
thin('00a7d900','00a75c20','??_GCNavQuadTreeNode@@UAEPAXI@Z','CNavQuadTreeNode::'+G,['Slot 0 of the class table 0x0129DCD4. Callee: the destructor 0x00A75C20.','Thin row: the compiler writes it beside the class table, in the file of the destructor.'])
thin('00a80340','00a76a80','??_GCNavNavigableLeafNode@@UAEPAXI@Z','CNavNavigableLeafNode::'+G,['Slot 0 of the class table 0x0129DDA4. Callee: the destructor 0x00A76A80.','Thin row: the compiler writes it beside the class table, in the file of the destructor.'])
thin('004df507','004df4e7','??_GCObstacleNavigatorExternalInterface@@UAEPAXI@Z','CObstacleNavigatorExternalInterface::'+G,['Slot 23 of the class table 0x01241D04. Callee: ~vector<const CSteeringAgent*> 0x004DF54F (DummyAgentList).','Thin row: the compiler writes it beside the class table, in the file of the copy constructor 0x004DF4E7.'])
thin('004df532','004df4e7','??_GCNavigatorExternalInterface@@UAEPAXI@Z','CNavigatorExternalInterface::'+G,['Slot 23 of the class table 0x01241D74.','Thin row: the compiler writes it beside the class table; the file of 0x004DF4E7 holds both.'])
thin('0049cdd0','004ab210','??_GCNavigatorManagerExternalInterface@@UAEPAXI@Z','CNavigatorManagerExternalInterface::'+G,['Slot 0 of the class table 0x01238B8C.','Thin row: the compiler writes it beside the class table; the file of 0x004AB210 holds it.'])
thin('00497870','00499ce0','??_GCAProgressDisplay@@UAEPAXI@Z','CAProgressDisplay::'+G,['Slot 0 of the class table 0x012387A0.','Thin row: the compiler writes it beside the class table, in the file of the constructor 0x00499CE0.'])
thin('00497850','00499ce0','?InitialiseTextures@CAProgressDisplay@@UAEX_N0@Z','CAProgressDisplay::InitialiseTextures(bool, bool) -- empty',['Slot 4 of the class table 0x012387A0. Both PDBs have the name, beside the deleting destructor of the class (progress_debug_display.obj).','Thin row: the body stands in the class; the compiler writes it with the class table, in the file of 0x00499CE0.'])
thin('00497860','00499ce0','?SetToDisplayText@CAProgressDisplay@@UAEX_N@Z','CAProgressDisplay::SetToDisplayText(bool) -- empty',['Slot 5 of the class table 0x012387A0. Both PDBs have the name, beside the deleting destructor of the class (progress_debug_display.obj).','Thin row: the body stands in the class; the compiler writes it with the class table, in the file of 0x00499CE0.'])
