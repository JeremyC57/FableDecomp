# names and descriptive lines of C_NSOUND_3; the reasons are those of the naming research (libpk has no PDB and no RTTI)
_P='libpk, no PDB or RTTI for the class; not in the name lists of Ego_r, FableWin and Ego_d; '
_R='PKCTRRedblackMap'
_T={
'00c08a80':('CSoundSystem','StopMusic','~CSoundSystem 0x00C09380 calls it first and then waits for the end of the music; it hands on to the music player at +0x60, which stops both streams at once'),
'00c08ae0':('CSoundSystem','WaitForMusic','polls the music player at +0x60 every 100 ms until it has finished; the only caller is ~CSoundSystem 0x00C09380, right after StopMusic 0x00C08A80'),
'00c12270':('CSoundEventManager','DetachBuffer','walks the event pool at +0x5C and restarts every event whose buffer at +0xA4 is the argument'),
'00c14dd0':('PKCDeferredBank','Advance','the object is CSoundSystem::Atmos at +0x64; libpk/CSoundAtmos.h declares it at this address'),
'00c15aa0':('CSoundPlayer','StopAll','the object is CSoundSystem::Player at +0x60; it hands on to CInstanceManager::StopAll 0x00C2D2D0 of the manager at +8'),
'00c15b00':('CSoundPlayer','IsFinished','WaitForMusic 0x00C08AE0 waits until it answers true; it asks the instance manager at +8 and answers true without one'),
'00c16c10':('_global','HasBankSegments','opens the segments LHAudioBankLookupTable and LHAudioBankCompData of a bank file by name and tells whether both are there; the caller 0x00C16F00 stops with "This bank is not a normal LUG!" when not'),
'00c17740':('PKCAutoDelete<CBankData>','GetChecked','its trace names libpk\\PKCAutoDelete.h line 32; its two callers own a CBankData; 0x00C17850 Release, line 42 of the same file, is a member of the same template'),
'00c1ac40':('PKCDefaultFileManager','PKCDefaultFileManager','its trace names PKCDefaultFileManager.cpp; the argument goes to the unit size at +0x84, which GetUnitSize 0x00C19F90 answers as a whole number'),
'00c1b200':(_R,'RotateLeft','the rotation of a red-black tree; DeleteFixup 0x00C1B560 calls it under this name'),
'00c1b250':(_R,'RotateRight','the rotation of a red-black tree; DeleteFixup 0x00C1B560 calls it under this name'),
'00c1b470':(_R,'InsertFixup','the repair of a red-black tree after Insert 0x00C1B720; the class of 0x00C1B560 and 0x00C1B7D0'),
'00c1b720':(_R,'Insert','puts a key and its value into a red-black tree and repairs it with InsertFixup 0x00C1B470; the class of 0x00C1B560 and 0x00C1B7D0'),
'00c1bd80':('_global','SetRolloffCurve','LHA::CEngine::SetRolloffCurve, a PDB name, hands its argument on to it in 0x00C10DD0; it sets the fall-off exponent to 2^-curve'),
'00c2d2d0':('CInstanceManager','StopAll','fades all instances out in time 0 and starts the idle ones on their end; CSoundPlayer::StopAll 0x00C15AA0 calls it'),
'00c2d7b0':('CAudioFormat','CheckPlayable','0 for codec 0 and unknown codecs, -1 for codecs 1 and 2; a member of the class like 0x00C2D840 to 0x00C2D920'),
'00c2d8e0':('CAudioFormat','HasLoop','tells whether loop start or loop end is set; 0x00C271F0 calls it under this name'),
'00c2d900':('CAudioFormat','GetLoopStart','answers the loop start at +4; 0x00C271F0 calls it under this name'),
'00c2d910':('CAudioFormat','GetLoopEnd','answers the loop end at +8, or the length without one; the twin of GetLoopStart 0x00C2D900'),
'00c12300':('CSoundEventManager','GetEventStatistics','lets every active event of the pool at +0x5C count itself into the five counters of CSoundEventStats and adds the allocated size of the sample pool; UpdateItems 0x00C11CB0 and TraceEvents 0x00C12720 walk the same pool'),
'00c271f0':('CPhysicalPlayer','Play','starts an event on a CODA source; the only caller, CSoundEvent::PlayPhysical 0x00C20A20, passes the playback position at +4 of the event, a SSamplePlaybackPosition'),
'00c356f0':('CSampleHeader','GetFormat','fills a CAudioFormat from the header; 0x00C267E0, the only caller, passes the size of the sample, which goes into the length'),
'00c10c90':('CSoundEventManager','GetPhysicalPlayer','a free physical player, or the one that the event found for the priority gives up; CSoundEvent::Play 0x00C21780 plays with the answer'),
'00c1ea60':('CSample','LoadData','copies the data of the sample into the pool memory of a stream buffer; the class of libpk/CCustomDriver.h, which declares it'),
'00c26410':('CStreamBuffer','AddUsers','off the idle or the busy list, users added, onto the busy list; libpk/CStreamBuffer.h declares it with the event manager as first argument, which every caller passes'),
'00c26480':('CStreamBuffer','RemoveUsers','off the busy list, users taken away, back onto it or, without users, unlocked and onto the idle list; the counterpart of AddUsers 0x00C26410'),
'00c312c0':('CWaveEntryMap','CreateEntry','makes an entry with the constructor 0x00C3B900 from the key and registers it in slot 9; its trace names libpk\\PKCAutoMap.h line 40'),
'00c351b0':('CVirtualPlayer','Start','libpk/CVirtualPlayer.h declares it; three functions of CSoundEvent start their virtual player at +0x78 with sample, position and pitch'),
'00c35510':('_global','PKCThreadProc','the thread procedure that the constructor 0x00C355E0 gives to CreateThread; its trace names PKCThreadManager.cpp'),
'00c35770':('CSampleHeader','FillPlayParameters','0x00C267E0 calls it and GetFormat 0x00C356F0 on the same header'),
'00c4b300':('PKCBufferedReader','PKCBufferedReader','its trace names PKCBufferedReader.cpp; the 12-byte parameter record is that of libpk/PKCBufferedReaderParams.h'),
'00c88780':('COggVorbisStream','COggVorbisStream','libpk/IAudioStream.h declares it; the caller 0x00C73AF0 builds the stream with the reader parameters')}
N={a:(c,m,_P+w) for a,(c,m,w) in _T.items() if a in new}
hd_={l.split('\t')[0]:l.split('\t')[1] for l in open(W+'oracles/descriptive_names.tsv') if '\t' in l}
ADD={a:('style',N[a][2]) for a in N if hd_.get(a)!=new[a][1]}
_K={   # names that stay, without a line at HEAD
'00c091f0':'one step of the sound library under its lock: drops what nobody uses, then updates mixer, events and atmosphere system; the timer 0x00C092D0 or Process 0x00C09270 calls it',
'00c11cb0':'walks the event pool at +0x5C and stops every active event that no longer plays; TraceEvents 0x00C12720 and 0x00C11F00 call it',
'00c12720':'builds the description of every active event of the pool, which the trace output of a debug build would print',
'00c12880':'hands the change bits at +0x7C8 to every active event, then the waiting events, the reverb and the resources get their turn; CSoundSystem::Update 0x00C091F0 calls it',
'00c1a510':'opens a file for reading and gives it a key; its traces name PKCDefaultFileManager.cpp lines 101 to 132; CreateFromFile 0x00C1ABB0 is the only caller',
'00c26090':'ends the load of a buffer: unlocks its memory, decodes the data and moves it to the idle list; CSoundEvent::Play 0x00C21780 and the load handler call it',
'00c267e0':'slot 0 of the class table 0x012B4018: the work of the stream load thread on one request'}
ADD.update({a:('style',_P+w) for a,w in _K.items() if a not in hd_ and a not in ADD})
GONE={}
slf.update({'0143bb14':'?g_soundSystemLock@@3VPKCCriticalSection@@A','0143bb2c':'?g_pfnAssertHook@@3P6IXPBD@ZA'})
