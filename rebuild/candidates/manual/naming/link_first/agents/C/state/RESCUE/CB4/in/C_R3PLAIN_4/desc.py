B="the PDB builds use another STL, so no PDB lists STLport's inner helpers; "
A="the PDBs list no instance of this template; "
C='one-source:caller-binding'; Y='layout:stlport'; O='best-evidence:callee spelling + order of the two destructors in one object'
I="it calls 0x00ADC250, the clear() of CVertexGroupBlockOptimiser::Blocks (list<CVertexGroupBlock>). The twin 0x%s has the same body: the lower one is ~_List_base, the higher one ~list, as in 0x00442330 / 0x00443290. No PDB set lists this STLport instance."
R="element pair<EReactionSpeechType, long> of 8 bytes, "
N="element pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32> > of 12 bytes, "
E="CVectorMap<CCharString, CCountedPointer<CEntityScriptBindingBase> >"
D={
'00680700':(C,B+R+"loop over __unguarded_linear_insert as in STLport 4.6 _algo.c"),
'00680dc0':(C,B+R+"called by sort 0x006813A0 and the final insertion sort"),
'006813a0':(C,A+R+"called by CSimVoice::Add 0x00680A40"),
'006fcb30':(C,B+N+"called only by __final_insertion_sort 0x006FCE50"),
'006fce50':(C,B+N+"called only by sort 0x006FD380"),
'006fd380':(C,A+N+"called by NAnimationEvents::CManager::AddEventToAnim 0x006FA3F0"),
'007597c0':(C,A+"element pair<EBodyLocation, CWoundMorphs::CEntry> of 44 bytes; called by GetPRandomWoundForLocation 0x00757870 and GetPWoundWithIndex 0x00757930"),
'00a82ac0':(Y,B+"copy loop over list<C2DLineF>, chosen by __false_type; the tag struct is spelled ABU as in every other STLport row"),
'00adc830':(O,I%'00ADC950'),
'00adc950':(O,I%'00ADC830'),
'00b44170':(C,A+"4-byte pointer elements; its fill insert 0x00B43F80 is the vector<CEngineMap*> member; called by CEngineWorldMap::AddMap 0x00B42D10"),
'00bbd580':(C,A+"8-byte iterator of the particle primitive group; called only at 0x00BBD9F8"),
'00c9cb60':('library-source:libvorbis','libvorbis 1.0.1 bitrate.c, static long LACING_ADJUST(long bytes), same body; __fastcall as the whole /Gr library; its eight callers are bitrate.c functions'),
'00cba190':(C,A+"non-const LowerBound of "+E+"; called by CScriptBase::OnScriptedEntityActivated 0x00CB8960"),
'00cba1f0':(C,A+"const LowerBound of "+E+"; the element type is the one of its callers"),
'00cbac70':(C,B+"heap helper of the sort of "+E+"; called only by __adjust_heap 0x00CBB4D0"),
'00cbb4d0':(C,B+"heap helper of the sort of "+E),
'00cbd310':(C,A+"container of "+E+"; called by CScriptBase::AddEntityScriptBinding 0x00CB8230"),
}
