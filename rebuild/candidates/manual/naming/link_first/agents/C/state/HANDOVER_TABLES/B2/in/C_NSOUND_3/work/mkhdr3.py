"""mkhdr3.py: the headers of the kit = the lane's head + C_NSOUND_2 + these replacements; writes n3/hdr. Every replacement is asserted."""
import os,re
L='SCRATCH/lanes/CD2/'; T=L+'tree/rebuild/include/'; N=L+'n2/hdr/'; H=L+'n3/hdr/'
def base(h): p=N+h; return open(p if os.path.exists(p) else T+h).read()
def put(h,R):
    t=base(h)
    for a,b in R: assert t.count(a)==1,(h,t.count(a),a[:80]); t=t.replace(a,b)
    os.makedirs(os.path.dirname(H+h),exist_ok=True); open(H+h,'w').write(t)
put('libpk/CAudioFormat.h',[('    unsigned long m_sampleRate;\n#ifdef FABLE_RETAIL_CAUDIOFORMAT_CTOR ','''    unsigned long m_sampleRate;
#ifdef FABLE_RETAIL_CAUDIOFORMAT_DEFAULT_CTOR    // opt-in (row 0x00C267E0, where it is expanded): one channel at 44.1 kHz, no data yet
    CAudioFormat() : m_length(0), m_loopStart(0), m_loopEnd(0), m_channels(1), m_codec(0), m_sampleRate(44100) { }
#endif
#ifdef FABLE_RETAIL_CAUDIOFORMAT_CTOR '''),
 ('    long CheckPlayable();   // 0x00C2D7B0\n#endif\n','''    long CheckPlayable();   // 0x00C2D7B0
#endif
#ifdef FABLE_RETAIL_CAUDIOFORMAT_LOOP            // opt-in, declarations only: the byte rate and the loop of the sample
    float GetBytesPerSecond();                   // 0x00C2D840
    long HasLoop();                              // 0x00C2D8E0
    unsigned long GetLoopStart() const;          // 0x00C2D900
    unsigned long GetLoopEnd() const;            // 0x00C2D910
    unsigned long GetBlockAlign();               // 0x00C2D7D0
    float GetBytesPerSample();                   // 0x00C2D970
#endif
''')])
put('libpk/CSoundEventGroup.h',[('''    void CheckState(long expected);
''','''    void CheckState(long expected);
#ifdef FABLE_RETAIL_CSOUNDEVENT_EVENT_PASSES               // opt-in, declarations only: what the manager's walks over its pool call
    long IsActive() const;                                              // 0x00C20840
    class CString Describe(CSoundEventManager* manager);                // 0x00C21040
#endif
'''),('    void UpdateManagerTime(CSoundEventManager* manager);   // 0x00C271E0 (opt-in, row 0x00C27540; declaration only)\n#endif\n','''    void UpdateManagerTime(CSoundEventManager* manager);   // 0x00C271E0 (opt-in, row 0x00C27540; declaration only)
#endif
#ifdef FABLE_RETAIL_CPHYSICALPLAYER_LAYOUT                 // opt-in (row 0x00C271F0): the members that Play fills; libpk/CCodaPlayback.h has the same object under its other name
    CSoundEvent*  m_pEvent;                                // +0x04
    void*         m_pSample;                               // +0x08 the CODA sample
    void*         m_pSource;                               // +0x0C the CODA source
    long          m_loopsLeft;                             // +0x10
    unsigned long m_loopPoint;                             // +0x14
    long          m_bArmed;                                // +0x18
    unsigned long m_priority;                              // +0x1C
    unsigned long m_length;                                // +0x20
    bool          m_bLooping;                              // +0x24
    bool          m_b3D;                                   // +0x25
    bool          m_bStarted;                              // +0x26
    bool          m_bEndTimerRunning;                      // +0x27
    bool IsLooping() const { return m_loopsLeft != 0; }
#endif
'''),('    long IsActive();                                                    // 0x00C20840','    long IsActive() const;                                              // 0x00C20840'),
 ('landed as ?IsActive@CSoundEvent@@QAEJXZ (0x00C123B0 binds it)','landed as ?IsActive@CSoundEvent@@QBEJXZ (0x00C123B0 binds it)')])
put('libpk/CSoundEventManager.h',[(' void Shutdown();                                        // 0x00C123B0 (landed spelling; table slot 19)\n',''' void Shutdown();                                        // 0x00C123B0 (landed spelling; table slot 19)
#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_EVENT_PASSES
 void Update();                                          // 0x00C12880
#endif
'''),(' long m_nextId;\n CSoundEvent* PlayDriver(void*,long,const CPKVoiceParams*,long);\n',''' long m_nextId;
#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_EVENT_PASSES     // opt-in, declarations only: the walks over the event pool that every frame makes
 void Update();                                                       // 0x00C12880
 void UpdateItems();                                                  // 0x00C11CB0
 void TraceEvents();                                                  // 0x00C12720
 void DetachBuffer(struct CStreamBuffer* buffer);                     // 0x00C12270
 void GetEventStatistics(struct CSoundEventStats* stats);             // 0x00C12300
 void AssignPendingItems();                                           // 0x00C10CD0
 void UpdateReverb();                                                 // 0x00C12040
#endif
 CSoundEvent* PlayDriver(void*,long,const CPKVoiceParams*,long);
'''),(' unsigned char Unrecovered7c0[0xC5];\n','''#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_EVENT_PASSES
 float Gain;                                            // +7C0
 unsigned char Unrecovered7c4[4];
 unsigned long Member7c8;                               // +7C8, the changes that Update hands to every event
 unsigned char Unrecovered7cc[4];
 float FadeInTime, FadeOutTime;                         // +7D0, +7D4: in ms; CPhysicalPlayer::Play 0x00C271F0 makes the attack and the release of the level envelope of them
 unsigned char Unrecovered7d8[0xAD];
#else
 unsigned char Unrecovered7c0[0xC5];
#endif
'''),(' virtual void SetReverbLevel(float,float);                                            // +144 0x00C118E0\n CSoundSystem* Owner;',''' virtual void SetReverbLevel(float,float);                                            // +144 0x00C118E0
#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_ASSIGN_PENDING   // opt-in: the pending-item pass (row 0x00C11330)
 void AssignPendingItems();                                                          // 0x00C10CD0
#endif
 CSoundSystem* Owner;''')])
put('libpk/PKCDefaultFileManager.h',[('    virtual ~PKCDefaultFileManager();\nprivate:','''    virtual ~PKCDefaultFileManager();
#ifdef FABLE_RETAIL_PKCDEFAULTFILEMANAGER_CTOR
    PKCDefaultFileManager(unsigned long unitSize);                     // 0x00C1AC40
#endif
private:''')])
t=base('libpk/PKCAutoFile.h'); i=t.index('struct CBankData;'); j=t.index('FABLE_STATIC_ASSERT(sizeof(PKCAutoFile)==4);'); n=t[:j].count('\n')+1
put('libpk/PKCAutoFile.h',[(t[i:j],''),('FABLE_STATIC_ASSERT(sizeof(PKCAutoFile)==4);','FABLE_STATIC_ASSERT_AT(%d, sizeof(PKCAutoFile)==4);'%n)])
put('libpk/CSoundPlayer.h',[('    void UpdatePitch();                                                                    // 0x00C15C00\n','''    void UpdatePitch();                                                                    // 0x00C15C00
#ifdef FABLE_RETAIL_CSOUNDPLAYER_STOP_ALL        // opt-in, declarations only: what the sound system calls when it ends
    void StopAll();                                                                        // 0x00C15AA0
    bool IsFinished();                                                                     // 0x00C15B00
#endif
''')])
put('libpk/CInstanceManager.h',[('#ifdef FABLE_RETAIL_CINSTANCEMANAGER_INSTANCES ','''#ifdef FABLE_RETAIL_CINSTANCEMANAGER_STATE           // opt-in, declarations only
    bool StartIdleInstances();                                            // 0x00C2D160: starts the idle instances; true when both have finished
    void StopAll();                                                       // 0x00C2D2D0
#endif
#ifdef FABLE_RETAIL_CINSTANCEMANAGER_INSTANCES ''')])
put('libpk/CSoundSystemOwner.h',[('''struct CProcessor_00c09110 {
    virtual void* Open(const unsigned short*);
    virtual ~CProcessor_00c09110();
};
struct CSoundSystemSetup {
    long   A0;              // +0x00
    long   A4;              // +0x04
    long   A8;              // +0x08
    int    LimitB;          // +0x0c
    int    LimitA;          // +0x10
    int    AgentCount;      // +0x14
    float  TimeStep;        // +0x18
    int    RangeMin;        // +0x1c
    int    RangeMax;        // +0x20
    void*  WorldKey;        // +0x24
    void*  World;           // +0x28
};
''','''class PKCFileManager;                                                // libpk/PKCFileManager.h
struct CSoundSystemSetup {                                           // LHA::CInitialiseOptions of FableWin.pdb and Ego_r.pdb: its members, 0x30 bytes
    unsigned int    PhysicalPlayers;                                 // +0x00
    unsigned int    VirtualPlayers;                                  // +0x04
    unsigned int    HeapSize;                                        // +0x08
    int             InternalProcess;                                 // +0x0C set: the timer updates the system, else Process does
    float           GameTurnFreq;                                    // +0x10 updates per second
    PKCFileManager* FileManager;                                     // +0x14 the file manager of the game (LHA::CFileManager), or none
    float           RolloffCurve;                                    // +0x18
    float           DefaultMinDist;                                  // +0x1C
    float           DefaultMaxDist;                                  // +0x20
    void*           DSWindow;                                        // +0x24
    void*           DebugInterface;                                  // +0x28
    const char*     XBoxDSPPath;                                     // +0x2C
};
'''),('''struct CSBAgents : CProcessor_00c09110 {
    CSBAgents(int count);
    unsigned char Data[4];
};
struct CSBDefaultAgents : CProcessor_00c09110 {
    CSBDefaultAgents(int n);
    unsigned char Data[0x84];
};
''',''),('    void FrameUpdate();\n    void WaitForSprite();\n','''    void StopMusic();                                                // 0x00C08A80 (descriptive, libpk has no PDB)
    void WaitForMusic();                                             // 0x00C08AE0 (descriptive, libpk has no PDB)
'''),('    CProcessor_00c09110* Loader;','    PKCFileManager* Loader;')])
put('libpk/CSampleRef.h',[('''#ifdef FABLE_RETAIL_EVENT_PLAY_QUEUE_PASS33
 struct CSample* GetSample();
#endif
#ifdef FABLE_RETAIL_CSAMPLEREF_GETSAMPLE
 struct CSample* GetSample() const; ''','''#if defined(FABLE_RETAIL_EVENT_PLAY_QUEUE_PASS33) || defined(FABLE_RETAIL_CSAMPLEREF_GETSAMPLE)
 struct CSample* GetSample() const; ''')])
# cure of 29 December, 09:00: members that four rows kept local classes for (RULES 07:43); declarations only, off by default
put('libpk/CSoundEventSet.h',[(' long AllocateHandle(CSoundEventManager*,long,long);\n#ifdef FABLE_RETAIL_CSOUNDEVENTSET_FINDWITHFIELD\n',''' long AllocateHandle(CSoundEventManager*,long,long);
#ifdef FABLE_RETAIL_CSOUNDEVENTSET_PLAYER_POOL
 // Opt-in, declarations only (row 0x00C10C90 CSoundEventManager::GetPhysicalPlayer): a free physical player from the pool at +0x1F8, and the busy one below a priority from the list at +0x228.
 void* GetFreeSlot();                                                // 0x00C21E50
 struct CSoundEventEntry* FindEntry(unsigned long key);              // 0x00C21EB0
#endif
#ifdef FABLE_RETAIL_CSOUNDEVENTSET_FINDWITHFIELD
''')])
put('libpk/CResourceVisitors.h',[('    void SendState(unsigned char unused);   // 0x00C2A7A0: sends a CGridCursorUpdateVisitor\n','''    void SendState(unsigned char unused);   // 0x00C2A7A0: sends a CGridCursorUpdateVisitor
#ifdef FABLE_RETAIL_CNAVIGATORSWITCH_SEND_ALL          // opt-in, declaration only (row 0x00C14DD0)
    void SendStateAndReset();               // 0x00C2A890: sends all three and clears m_state
#endif
''')])
put('libpk/CStreamBuffer.h',[('    void* GetPoolData(CSoundEventManager* manager);\n','''    void* GetPoolData(CSoundEventManager* manager);
#ifdef FABLE_RETAIL_LIBPK_STREAM_BUFFER_COVERS         // opt-in, declaration only (row 0x00C22080)
    bool Covers(long key);                       // 0x00C26280: whether the users are at least `key`
#endif
#ifdef FABLE_RETAIL_LIBPK_STREAM_BUFFER_DATA_ADDRESS   // opt-in, declaration only (row 0x00C271F0): GetData as below, without its opaque tail
    long GetData(CSoundEventManager* manager);   // 0x00C26240
#endif
''')])
put('engine/CString.h',[('    CString& __fastcall operator<<(double value);            // 0x00C0DED0 ??6CString@@QAIAAV0@N@Z\n#endif\n','''    CString& __fastcall operator<<(double value);            // 0x00C0DED0 ??6CString@@QAIAAV0@N@Z
#endif
#ifdef FABLE_RETAIL_CSTRING_APPEND_UNSIGNED                  // opt-in, declaration only (row 0x00C1A510)
    CString& __fastcall operator<<(unsigned int value);      // 0x00C0DEF0 ??6CString@@QAIAAV0@I@Z
#endif
''')])
put('libpk/PKCHandleBasedMemoryPool.h',[('    void*                 Buffer;               // +0x04\n','''#ifdef FABLE_RETAIL_LIBPK_POOL_ALLOCATEDSIZE
    long GetAllocatedSize() const { return AllocatedSize; }          // opt-in (row 0x00C12300), inline; FableWin.pdb and Ego_d.pdb: ?GetAllocatedSize@CHandleBasedMemoryPool@@QBEJXZ of the engine twin
#endif
    void*                 Buffer;               // +0x04
''')])

# last pass (29 December): one description each of PKCBufferedReader, PKCDefaultFileManager and the open-file map (w/hdr3.py)
exec(open(L+'n3/w/hdr3.py').read())
open(H+'libpk/PKCTRRedblackMap.h','w').write(MAP); open(H+'libpk/PKCBufferedReader.h','w').write(reader(base('libpk/PKCBufferedReader.h')))
_t=open(H+'libpk/PKCDefaultFileManager.h').read(); open(H+'libpk/PKCDefaultFileManager.h','w').write(manager(_t))
