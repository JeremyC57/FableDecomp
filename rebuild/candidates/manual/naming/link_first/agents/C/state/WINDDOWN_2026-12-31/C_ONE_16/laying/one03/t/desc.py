# desc.py KIT OUT: DESCRIPTIVE.tsv add lines for the kit's new self names that no PDB name set lists
from lib import *
k,o=sys.argv[1:3]
def fam(n):
    m=re.search(r'PAU\?\$pair@(\w+?)@(?:std@@|\?|@)',n)
SP={'0099b070':('best-evidence:pdb-name-wchar-mangling',"PDB name CWideString::FindCharPos in VC7.1's default wchar_t mangling: the PDB sets spell the parameter `_W`, the lane builds `unsigned short` `G` (as 0x00540320)"),
 '00754b90':('best-evidence:layout','destructor of the one Ego_r.pdb class with these members at these offsets; compiler-generated in both PDBs; no other source'),
 '006951a0':('best-evidence:header-template-instance','converting copy constructor of std::pair<const long,CCharString> from pair<long,CCharString>, shared utility header; the one caller 0x00694890 inserts such a pair into its map'),
 '0047b630':('best-evidence:header-template-instance','STLport __uninitialized_fill_n of the shared header; element CHeroLogBook::CQuestObjectiveDesc from the one caller 0x0047C030'),
 '006e68a0':('best-evidence:header-template-instance','STLport __uninitialized_copy of the shared header; element CScriptConversation::CConversationLine from the caller 0x006E6A30'),
 '007ac8f0':('best-evidence:header-template-instance','STLport __uninitialized_copy of the shared header; element by its copy constructor 0x0099EC30 = CCharString; const source, because 0x0044B120 holds the instantiation with a non-const one'),
}

SP.update({
 '00511f10':('best-evidence:header-template-instance','std::_Construct of pair<const CCharString,long>; map CWorldMap::LoadedScriptedMapBrushes; the PDBs spell the second parameter const T&, the shared header T'),
 '00511f30':('best-evidence:header-template-instance','std::_Construct of pair<const CCharString,C2DVector>; map CRegion::MiniMapRegionExitTextOffsets; the PDBs spell the second parameter const T&, the shared header T'),
 '00518b60':('best-evidence:header-template-instance','std::_Construct of CStaticMapGenerationVisibiilityInfo::CSeaBodyDesc; FableWin.pdb 0x01CE9500 (world_map.obj) spells the second parameter const T&'),
 '006fb1a0':('best-evidence:header-template-instance','std::_Construct of pair<CCharString,float>; the pair with a const key is 0x00A537D0, and one COMDAT name has one address'),
 '00a537d0':('best-evidence:header-template-instance','std::_Construct of pair<const CCharString,float> (lib_3d_animation_2.obj); the PDBs spell the second parameter const T&, the shared header T'),
 '00a2a330':('best-evidence:header-template-instance','std::_Construct of CMeshDataBank::CLipSyncEntry; FableWin.pdb 0x03161930 spells the second parameter const T&'),
 '00a6ed60':('best-evidence:header-template-instance','std::_Construct of pair<CCharString,C3DDummyObject>; FableWin.pdb 0x0310A6C0, directly behind the one of C3DHelperPoint 0x0310A600, as here 0x00A6ED60 behind 0x00A6ED30'),
 '004b82d0':('best-evidence:header-template-instance','std::_Construct of pair<CCharString,unsigned long>; CQuestManager::PendingQuestsToDeactivate; FableWin.pdb 0x01C759E0'),
 '006f0560':('best-evidence:header-template-instance','std::_Construct of pair<const CCharString,sequence creator> (CCombatSequenceBase*(__fastcall*)(CThingCreatureBase&,CThingCreatureBase&)); FableWin.pdb 0x0243E4E0'),
 '0086aaf0':('best-evidence:header-template-instance','std::_Construct of CRandomAppearanceMorph::CMorphSet::CMorphSetSkeletalMorph; FableWin.pdb 0x028AC320'),
 '005e0f40':('best-evidence:header-template-instance','std::_Construct of pair<const CCharString,CIVCountedPointer<CAnimComponentBase> >; FableWin.pdb 0x01FADB10 (animation_set.obj)'),
 '00cba4a0':('best-evidence:header-template-instance','STLport __uninitialized_copy of pair<CCharString,CCountedPointer<CEntityScriptBindingBase> >; its one caller is that vector 0x00CBC940'),
 '00cba4e0':('best-evidence:header-template-instance','STLport __uninitialized_fill_n of pair<CCharString,CCountedPointer<CEntityScriptBindingBase> >; its one caller is that vector 0x00CBC940'),
 '00cbc940':('best-evidence:header-template-instance','STLport vector::_M_insert_overflow of pair<CCharString,CCountedPointer<CEntityScriptBindingBase> >; it releases the elements with 0x00CBB200 of the same pair'),
})
q=[l.split('\t') for l in open(L+'/k/'+k+'/HAND.tsv').read().split('\n')[1:] if l]
out=['action\taddress\tsymbol\tbasis\tnote']
have={l.split('\t')[0]:l.split('\t')[1] for l in open(W+'/rebuild/oracles/descriptive_names.tsv').read().split('\n') if '\t' in l}
for x in sorted(q):
    if x[0]!=x[3] or x[1]==x[2]: continue
    a,n=x[0],x[2]
    if a not in SP and pdb(n): continue
    if a in have:
        if have[a]!=n: print('REPLACE',a,have[a],n)
        continue
    if a in SP: b,t=SP[a]
    elif n.startswith('??$_Destroy@'): b,t='best-evidence:header-template-instance','STLport _Destroy of the shared header for this class; the destructor it runs is compiler-generated in the PDBs, the member layout is Ego_r.pdb\'s'
    else: b,t='best-evidence:header-template-instance','STLport 4.6 sort family of the shared header instantiated for this element and comparator; both from the PDB map the family sorts; callers and callees are of the same instantiation'
    out.append('\t'.join(('add',a,n,b,t)))
open(o,'w').write('\n'.join(out)+'\n'); print(k,len(out)-1)
