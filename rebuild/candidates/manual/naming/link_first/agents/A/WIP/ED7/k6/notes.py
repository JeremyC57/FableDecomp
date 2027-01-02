MODEL={'004cbbb0':'second type of the pair is CTCBase* as in FableWin.pdb; shared headers in place of local classes; new test on the object'}
BASIS={'004cbbb0':('best-evidence:header-template-instance','no PDB has STLport; FableWin.pdb has pair<CIntelligentPointer<CThing>, CTCBase*> in thing.obj only, and no other pair of CIntelligentPointer<CThing> there; the address stands among the functions of that object, between the destructor 0x004CB450 and the list clear 0x004CC370 of the same pair, right behind its other constructor 0x004CBB80; the same pair with int, long and float stands at 0x0080DEF0, 0x0080DF20 and 0x00788DA3')}
CALLERS=[]; HOMES={}
CAND=r'pair<\s*CIntelligentPointer<CThing>'
RELABEL={'004cbbb0':('std::pair<CIntelligentPointer<CThing>,CTCBase*>','pair'),'0042fc66':('CDefPointer<const CFrontEndDef>','Reset'),'00655230':('CDefPointer<const CMeleeCombatAbilityDef>','Reset'),'00cd23da':('CDefPointer<const CScriptDef>','Reset')}
from src import UNW
EXTRA={a:'comment only: the Leaf line names the parent as self_symbols.tsv and the source of the parent do' for a in UNW}
