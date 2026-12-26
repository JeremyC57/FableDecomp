import sys
S='/tmp/claude-0/s/912842151751/scratchpad/'; R=S+'lanes/CB2/r/C_STREAMTAB_1/'
W=(sys.argv[1] if len(sys.argv)>1 else S+'wt_cb2_h')+'/rebuild/include/engine/'
def ed(h,*prs):
    t=open(W+h).read()
    for a,b in prs:
        assert t.count(a)==1,(h,a,t.count(a)); t=t.replace(a,b)
    open(R+'inc/engine/'+h,'w').write(t)
a='''#ifdef FABLE_RETAIL_CDATAINPUTSTREAM_SOURCE_CTOR
'''
ed('CDataInputStream.h',(a,'''#ifdef FABLE_RETAIL_CDATAINPUTSTREAM_OPENSTREAM
    // Opt-in (lib_data_stream.cpp, 0x00993B50): Ego_r.pdb + FableWin.pdb ?OpenStream@CDataInputStream@@QAEXPBEJJ@Z; expanded at every call in Fable.exe.
    void OpenStream(const unsigned char* source, long size, long chunk_bytes_remaining);
#endif
'''+a))
a='''    void OpenMemorySource(const void*,unsigned long);
'''
ed('CMemoryDataInputStream.h',(a,a+'''#ifdef FABLE_RETAIL_CMEMORYDATAINPUTSTREAM_OPENSTRINGSOURCE
    void OpenStringSource(const CCharString&);   // both PDBs; expanded in 0x00995F50, no copy in Fable.exe
#endif
'''))
a=''' virtual void SetPosition(unsigned long pos);
'''
ed('CCompressedMemoryDataInputStream.h',(a,'''#ifdef FABLE_RETAIL_CCOMPRESSEDMEMORYDATAINPUTSTREAM_OPENMEMORYSOURCE
 // Opt-in (lib_data_stream.cpp, 0x00993B50): Ego_r.pdb + FableWin.pdb, both public.
 CCompressedMemoryDataInputStream(const void* source, unsigned long source_size, long buffer_size);   // 0x00996990
 void OpenMemorySource(const void* source, unsigned long source_size, long buffer_size);              // 0x00996A40
#endif
'''+a))
a='''#ifdef FABLE_RETAIL_CCOMPRESSORZLIB_STREAM_INPUT
    // Opt-in (hand3c2'''
ed('CCompressorZlib.h',(a,'''#ifdef FABLE_RETAIL_CCOMPRESSORZLIB_STREAM_OUTPUT
    // Opt-in (rows 0x009967E0, 0x00A3A7F0, 0x00A3A8C0, 0x00A3ACC0): Ego_r.pdb + FableWin.pdb. Declarations only.
    unsigned long CompressStream(void* dst, unsigned long dst_size);                       // 0x00A3A7F0
    unsigned long FinishCompressStream(void* dst, unsigned long dst_size, bool& finished); // 0x00A3A8C0
    void FinishCompressStream();                                                           // 0x00A3A930
private:
    void SetupStream(z_stream_s& stream, const void* src, unsigned long src_size, void* dst, unsigned long dst_size);   // expanded in 0x00A3ACC0
public:
#endif
'''+a))
