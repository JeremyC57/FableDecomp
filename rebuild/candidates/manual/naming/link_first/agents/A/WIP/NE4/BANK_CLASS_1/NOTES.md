# BANK_CLASS_1 notes (CStreamSoundBank kit), 14:55
- Load chain: the source of 00c17400 / 00c16d90 (same text) emits, with /EHsc /GS, 00c17640 174a0 16ce0 16d90 17400 EQUAL; 00c16f00 EQUAL only without /GS (as its row has it).
  So one text serves all six; 00c174a0 and 00c16ce0 take the text of 00c17400 (header CScriptHost.h, CBankProcessor.h, PKCAutoFile.h), names LoadBankByFormat and RunBankProcessor.
- Names: one per address: 16ce0 RunBankProcessor, 16d90 ProcessBankEntry, 16f00 ReadDeferredBank, 17400 ReadMetadataBank, 174a0 LoadBankByFormat, 17640 OpenBankFile; 17940 PKSerialiseLoad<CBankData> (not ReadMetadataData).
- 00c17740 self name GetChecked@CAutoDeletePointer, callers CBankDataOwner (17400), PKCAutoDelete<CBankData> (17940): one name to choose = PKCAutoDelete<CBankData>::GetChecked (trace string names PKCAutoDelete.h) if claimable.
- 00c30840 landed CreateNewInstance@CInstanceOwner_00c30840, callers AddError@CLoadLog.
- Full layout, slots, members, other spellings: see the summary part of STATE_NE4.md.
