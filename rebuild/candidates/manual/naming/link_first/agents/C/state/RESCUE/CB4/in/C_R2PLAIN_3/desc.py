B="the PDB builds use another STL, so no PDB lists STLport's inner helpers; "
A="the PDBs list no instance of this template; "
C='one-source:caller-binding'; O='best-evidence:callee spelling + order of the two destructors in one object'
def _d(x,l,t): return (O,"it calls %s. The twin %s has the same body: the lower one is ~_List_base, the higher one ~list, as in 0x00442330 / 0x00443290; unreferenced in Fable.exe. No PDB set lists this STLport instance."%(l,t))
_F='0x009C6CC0, the clear() of list<CCountedPointer<const CFileInstaller::CFileInfo> >'; _M='0x00A0A720, the clear() of list<CMeshBankManager::CMeshDataBankInfo>'
_G="element pair<long, CAIStateGroupBase*>, greater key first, "; _T="element CIntelligentPointer<const CThing>, compared by a function pointer, "; _H="element pair<long, EHeroAbility>, "
D={
'0088c7c0':(C,B+_G+"called only by __adjust_heap 0x0088CA20"),
'0088ce60':(C,B+_G+"it calls __linear_insert 0x0088CD30"),
'009267a0':(C,B+_T+"called by __partial_sort 0x00927910 and sort 0x00927B60 of the same instantiation"),
'00927b60':(C,A+_T+"its only caller is CAIStateGroup_OpenAndCloseShop::Update 0x00926ED0"),
'005f7d85':(C,B+_H+"called only by __adjust_heap 0x005F8648 of the same instantiation"),
'005fa0c3':(C,A+_H+"front end of __partial_sort 0x005F9D4E"),
'00680460':(C,B+"element pair<EReactionSpeechType, long>, called only by __adjust_heap 0x00680750"),
'0057eff0':(C,B+"24-byte elements, called by three members of vector<CHeroMarriageInfo>, which pass &_M_end_of_storage"),
'009c6ec0':_d(0,_F,'0x009C7020'),'009c7020':_d(0,_F,'0x009C6EC0'),'00a0a840':_d(0,_M,'0x00A0A880'),'00a0a880':_d(0,_M,'0x00A0A840'),
'0053ca7b':(C,A+"element pair<long, long>, the body of 0x00593ADE; called by NUISystem::CList::SaveState 0x0053852B and by two list members"),
'0065fe9a':(C,B+"it destroys CCountedPointer<CVillageTaskPatrol> values with 0x0065D507; called only by ~_List_base at 0x0066062B"),
}
