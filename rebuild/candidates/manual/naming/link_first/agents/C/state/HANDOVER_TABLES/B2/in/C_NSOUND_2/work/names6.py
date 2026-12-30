# names and descriptive lines of C_NSOUND_2; the reasons are those of the naming research (libpk has no PDB and no RTTI)
_P='libpk, no PDB or RTTI for the class; in none of the three PDB files Ego_r, FableWin and Ego_d (raw search); '
_Q='PKCStaticQueue<SDecoderMessage>'; _R='PKCStaticQueue<unsigned long>'; _M='PKCMailbox<SDecoderMessage>'; _A='PKCAutoDeleteArray<unsigned short>'; _W='PKCWideString'
_T={
'00c167e0':(_W,'GetBuffer','answers 0 when the count at +4 is 0, else the address of element 0 through the checked index 0x00C16B10; the non-const twin of GetText 0x00C16800; name after CString::GetBuffer of MFC'),
'00c16800':(_W,'GetText','the const reader of the text: 0 when the count at +4 is 0, else the address of element 0; libpk/PKCWideString.h has the name'),
'00c16820':(_W,'Assign','copies a text into the array: resize 0x00C169D0, copy, end mark; libpk/PKCWideString.h has the name'),
'00c16890':(_W,'operator const unsigned short*','a jump to GetText 0x00C16800; CInstanceManager::UseInstance 0x00C2D260 passes the string to a text parameter with it'),
'00c168a0':(_W,'operator unsigned short*','a jump to GetBuffer 0x00C167E0; the pair to 0x00C16890'),
'00c168b0':(_W,'PKCWideString','constructor from a text: both words zero, then Assign 0x00C16820; the shape of the copy constructor 0x00C16900'),
'00c16900':(_W,'PKCWideString','copy constructor: both words zero, then the text of the other string assigned'),
'00c16950':(_W,'operator=','assigns the text of the other string and returns this'),
'00c169d0':(_A,'Resize','its trace names libpk\\PKCAutoDeleteArray.h line 57; the unsigned long instance is 0x00C31810'),
'00c16b10':(_A,'operator[]','its trace names libpk\\PKCAutoDeleteArray.h line 77; the unsigned long instance is 0x00C2EBC0'),
'00c2d260':('CInstanceManager','UseInstance','starts the request on the instance with the given index'),
'00c2d2f0':('CInstanceManager','CInstanceManager','the two streams a sound player fades between; the reader parameters, three counts, the gain, two instances of 0x180 bytes; names itself .\\CInstanceManager.cpp in 0x00C2D5E0'),
'00c355e0':('PKCThreadManager','PKCThreadManager','its trace names .\\PKCThreadManager.cpp line 23; keeps the target, creates the thread on 0x00C35510 with the stack size of the parameters and sets its priority; the destructor 0x00C354A0 ends the same three members. The record PKCThreadParams (stack size, priority) has its name after what CreateThread and SetThreadPriority get from it, in the form of PKCBufferedReaderParams'),
'00c35510':('_global','PKCThreadProc','the thread procedure that the constructor 0x00C355E0 gives to CreateThread; its trace names PKCThreadManager.cpp'),
'00c25b10':('CTimerHost','CTimerHost','the 0x18-byte object that CSoundEventManager 0x00C11D00 keeps at +0x7C4: a PKCTimerManager and its PKCThreadManager; its trace names .\\PKCTimerManager.cpp line 10. The record PKCThreadParams in the name is that of 0x00C355E0'),
'00c354a0':('PKCThreadManager','~PKCThreadManager','waits for the semaphore, sleeps, closes the thread handle; the object is built by 0x00C355E0, whose trace names .\\PKCThreadManager.cpp'),
'00c38510':('CSoundAtmosChannel','GetGain','reads the ramped gain at +0x0C, a member of CSoundAtmosChannel in libpk/CSoundAtmos.h; 0x00C38550 behind it is Update of that class'),
'00c38830':('CInstance','IsFinished','the state word at +0xF8 is 6; the users in CInstanceManager call it so'),
'00c38840':('CInstance','IsIdle','the state word at +0xF8 is 0; the users in CInstanceManager call it so'),
'00c38870':('CInstance','GetLoopCount','answers the word at +0x178: the loops left, LoopCount of LHA::CMusicPlayOptions (FableWin.pdb, Ego_r.pdb) as CPKDecompressedStream::Read 0x00C62790 counts it down, sent with every answer of the decoder'),
'00c38880':('CInstance','GetPosition','answers the word at +0x174: the position of the stream, sent with every answer of the decoder; CSoundPlayer::GetEngineStatus 0x00C15D50 divides it by the length and gives the quotient out as position, the name in the PDBs'),
'00c38890':('CInstance','GetLength','answers the word at +0x170: slot 1 of the decoder, IAudioStream::GetLength, sent with the answer to the open request; the divisor in CSoundPlayer::GetEngineStatus 0x00C15D50'),
'00c38a20':('CInstance','Start','asks the decoder to end and sets the state to 5; StartIdleInstances 0x00C2D160 calls it for every idle instance'),
'00c38cd0':('CInstance','Setup','sets the fade, sends the open and the seek request to the decoder and sets the state to 1; CInstanceManager::UseInstance 0x00C2D260 calls it; the parameter types are those of the three functions that get them'),
'00c3a8f0':('CInterpolatedFloat','IsSettledAtZero','the ramp has ended and its value is 0, answered as bool (its caller tests al at 0x00C38FC8); the class of 0x00C3A7A0, 0x00C3A950 and 0x00C3A970 beside it'),
'00c46f40':('CAmbientSource','GetVolume','the gain of the channel times the scale of the owner; libpk/CAmbientSource.h declares it at this address'),
'00c47ea0':('SOpenArgs','~SOpenArgs','compiler-made: destroys the name at +0x10'),
'00c47eb0':('SDecoderMessage','OpenArgs','answers the address of the arguments of the open message, +0x04; Run 0x00C47F10 uses it for type 1'),
'00c47ec0':('SDecoderMessage','CloseReply','answers the address of the reply pointer of the close message, +0x20; Run 0x00C47F10 uses it for type 2'),
'00c47ed0':('SDecoderMessage','SeekArgs','answers the address of the arguments of the seek message, +0x24; Run 0x00C47F10 uses it for type 3'),
'00c47ee0':('SDecoderMessage','ReadArgs','answers the address of the arguments of the read message, +0x34; Run 0x00C47F10 uses it for type 4'),
'00c47ef0':('SDecoderMessage','ExitReply','answers the address of the reply pointer of the exit message, +0x3C; Run 0x00C47F10 uses it for type 5'),
'00c47f00':('CASyncDecoder','PostRequest','sends a message to the mailbox at +0x18; the five Request functions call it'),
'00c47f10':('CASyncDecoderWorker','Run','slot 0 of the class table 0x012B8034, which 0x00C485E0 and 0x00C48220 store: the loop that answers the messages'),
'00c48220':('CASyncDecoderWorker','~CASyncDecoderWorker','stores the class table 0x012B8034, destroys mailbox and queue'),
'00c48300':('CASyncDecoder','RequestSeek','sends a message of type 3 with mode, amount, user data and reply'),
'00c483a0':('CASyncDecoder','RequestRead','sends a message of type 4 with frame and reply'),
'00c48430':('CASyncDecoder','RequestExit','sends a message of type 5 with the reply; type 5 ends the loop of Run 0x00C47F10'),
'00c484b0':('CASyncDecoder','RequestOpen','sends a message of type 1 with file manager, name, reader parameters and reply; Run 0x00C47F10 gives them to the constructor 0x00C62920'),
'00c48560':('CASyncDecoder','RequestClose','sends a message of type 2 with the reply'),
'00c485e0':('CASyncDecoderWorker','CASyncDecoderWorker','stores the class table 0x012B8034, builds the queue for 8 messages at +0x04 and its mailbox at +0x18; 0x00C48640 alone calls it'),
'00c48740':('SDecoderMessage','~SDecoderMessage','compiler-made: destroys the name at +0x14; the element destructor of the queue'),
'00c48770':('SOpenArgs','SOpenArgs','compiler-made copy constructor: four words, the name by its copy constructor 0x00C16900, the reply'),
'00c48800':(_M,'PKCMailbox','the body of the other mailbox constructors 0x00C1AFD0 and 0x00C49B30: lock, queue at +0x18, semaphore at +0x1C'),
'00c48860':(_M,'Receive','waits for the semaphore, takes the oldest message under the lock; its trace names libpk\\PKCMailbox.h line 63, like 0x00C49FF0'),
'00c48960':(_M,'Send','under the lock: 1 when the queue is full, else counts the semaphore up, pushes the message and answers 0; the body of 0x00C49B90'),
'00c48d90':('SOpenArgs','SOpenArgs','zero reader parameters and an empty name'),
'00c48db0':(_Q,'~PKCStaticQueue','stores the class table 0x012B8024 and frees the array of messages'),
'00c48de0':(_Q,'GetCount','slot 2 of the class table 0x012B8024; the model row is 0x00C49B10'),
'00c48df0':(_Q,'IsFull','slot 3 of the class table 0x012B8024; the model row is 0x00C49B20'),
'00c48e00':(_Q,'Pop','slot 0 of the class table 0x012B8024; its trace names libpk\\PKCStaticQueue.h line 67'),
'00c48f20':(_Q,'OldestIndex','write index minus count, wrapped by the capacity; Pop 0x00C48E00 calls it; the model row is 0x00C49FE0'),
'00c48f30':('SDecoderMessage','SDecoderMessage','the element constructor of the queue: type 0 and empty open arguments'),
'00c48f80':(_Q,'PKCStaticQueue','stores the class table 0x012B8024 and builds the array of messages; 0x00C485E0 calls it with 8'),
'00c49100':('SDecoderMessage','operator=','Push 0x00C49010 calls it to store a message in the array'),
'00c4bb00':(_R,'~PKCStaticQueue','stores the class table 0x012B8364 and frees the array of request ids; called for the queue of PKCBufferedReader at +0x34'),
'00c4be80':(_R,'PKCStaticQueue','stores the class table 0x012B8364 and allocates the array of request ids; PKCBufferedReader 0x00C4B300 calls it; Pop 0x00C4BEB0 answers in eax, so the item is a plain word')}
_T['00c259c0']=('PKCThreadManager',"`scalar deleting destructor'",'compiler-made: calls ~PKCThreadManager 0x00C354A0, then operator delete when bit 0 of the flags is set')
N={a:(c,m,_P+w) for a,(c,m,w) in _T.items() if a in new}
hd_={l.split('\t')[0]:l.split('\t')[1] for l in open(W+'oracles/descriptive_names.tsv') if '\t' in l}
ADD={a:('style',N[a][2]) for a in N if hd_.get(a)!=new[a][1]}
ADD.pop('00c259c0',None)   # the compiler's own name on a class with descriptive lines: no line of its own (coordinator, 29 December 22:05); the generated name's line goes
ADD['012b8034']=('style',_P+'the class table with one slot, Run 0x00C47F10, stored by 0x00C485E0 and 0x00C48220'); NM['012b8034']='??_7CASyncDecoderWorker@@6B@'
ADD['012b8364']=('style',_P+'the class table with four slots: Pop 0x00C4BEB0, Push 0x00C4BB20, GetCount 0x00C4BC00, IsFull 0x00C4BC10; stored by 0x00C4BE80 and 0x00C4BB00'); NM['012b8364']='??_7?$PKCStaticQueue@K@@6B@'
GONE={('00c4be80','??_7?$PKCStaticQueue@USReadRequest@@@@6B@'):('00c4be80','??_7?$PKCStaticQueue@K@@6B@'),
 # the interface has no class table in Fable.exe and none in the object any more; the one table of the row stands for it
 ('00c4be80','??_7?$PKCQueue@USReadRequest@@@@6B@'):('00c4be80','??_7?$PKCStaticQueue@K@@6B@')}
slf.update({'0143bb2c':'?g_pfnAssertHook@@3P6IXPBD@ZA','012b1eb8':'__real@c0490fdb','0128f604':'__real@40490fdb'})
