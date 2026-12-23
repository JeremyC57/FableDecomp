T=[('0048d0d0','std::vector<CThingHolySite*>','_M_insert_overflow','both callers are the for_each over CFillListIfPlayerStart, whose member is vector<CThingHolySite*>& Sites (Ego_r.pdb)','one-source:caller-binding'),
('0048d5c0','std','for_each','FableWin.pdb 0x01AD7960 and Ego_r.pdb 0x00496560','one-source:caller-binding'),
('004adcb0','std','for_each','FableWin.pdb 0x01B5E8B0, with the functor in the unnamed namespace of the CWorld file',None),
('006a9640','CThingPlayerCreature','GetCurrentRelativeMovementAngleXY','Ego_r.pdb and FableWin.pdb: a const member',None),
('00619470','CPersistContext_TransferableVector<CHeroLogBook::CHeroLogBookEntry::ECategory>','Resize','FableWin.pdb 0x020C8CD0; slot 1 of the class table 0x012571A0',None),
('00619620','_global','GFSerialiseVectorBinaryIn<CHeroLogBook::CHeroLogBookEntry::ECategory>','FableWin.pdb 0x020CFB10; the caller 0x00619890 is TransferVector of the same element',None),
('00619890','CPersistContext','TransferVector<CHeroLogBook::CHeroLogBookEntry::ECategory>','Ego_r.pdb 0x00668310 and FableWin.pdb; the caller 0x00606300 binds it',None),
('00778b30','CTCFamilyMember','AddRelative','Ego_r.pdb and FableWin.pdb; the caller 0x00832260 binds it',None),
('007f7810','CTCActivationReceptorBase','AddTrigger','Ego_r.pdb and FableWin.pdb; the caller 0x0077B1C0 passes itself as the trigger',None),
('00c73ea0','CTestToneAudioStream','~CTestToneAudioStream','only caller is the deleting destructor 0x00C73F80, slot 0 of the vftable 0x012BF014','style'),
('00c88890','CNullAudioStream','~CNullAudioStream','only caller is the deleting destructor 0x00C88900, slot 0 of the vftable 0x012BF1DC','style')]
WHY={'0048d5c0':'for_each over list<CClass*> with CFillListIfPlayerStart is in FableWin.pdb and Ego_r.pdb; their iterator is the debug library one, retail has the STLport iterator','00c73ea0': 'destructor of the descriptive class of libpk/IAudioStream.h, by its only caller 0x00C73F80; no PDB name','00c88890': 'destructor of the descriptive class of libpk/IAudioStream.h, by its only caller 0x00C88900; no PDB name','0048d0d0':'both callers are the for_each over CFillListIfPlayerStart (Ego_r.pdb), whose member is vector<CThingHolySite*>; no PDB set lists this STLport instance'}
