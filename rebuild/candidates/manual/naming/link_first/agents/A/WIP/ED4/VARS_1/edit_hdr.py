"""edit_hdr.py : header switches of E4_VARS_1"""
def sub(p,a,b):
    t=open(p,encoding='utf-8',newline='').read(); n='\r\n' if '\r\n' in t else '\n'; a=a.replace('\n',n); b=b.replace('\n',n)
    assert t.count(a)==1,(p,t.count(a)); open(p,'w',encoding='utf-8',newline='').write(t.replace(a,b))
H='rebuild/include/engine/'
sub(H+'CMemoryAllocatorVariableSize.h','''        void Init(void* memory, long size, CMemoryAllocatorVariableSize* parent);   // 0x00A65410
''','''        void Init(void* memory, long size, CMemoryAllocatorVariableSize* parent);   // 0x00A65410
#ifdef FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE_CONSOLIDATEADJACENT
        // Retail opt-in (row 0x00A65590): Ego_r.pdb and FableWin.pdb
        // ?ConsolidateAdjacentFreeAreas@CMemoryAreaChunk@CMemoryAllocatorVariableSize@@QAEXPAVCMemoryArea@2@@Z. Declaration only.
        void ConsolidateAdjacentFreeAreas(CMemoryArea* area);
#endif
''')
sub(H+'CEngineEnvironment.h','''    // The clamp is spelled as WorldFrameUpdate 0x00B52B30 spells its own (below the minimum: the minimum; above the maximum: the maximum).
''','''#ifdef FABLE_RETAIL_CENGINEENVIRONMENT_ALWAYSUPDATE_SET
    // Retail opt-in (row 0x00B23B90 CEngine::SetEnvironmentalEffectsAlwaysUpdate): FableWin.pdb
    // ?SetEnvironmentalEffectsAlwaysUpdate@CEngineEnvironment@@QAEX_N@Z, inline in retail (the byte store at +0x650).
    void SetEnvironmentalEffectsAlwaysUpdate(bool on) { EnvironmentalEffectsAlwaysUpdate = on; }
#endif
#ifdef FABLE_RETAIL_CENGINEENVIRONMENT_INTERPOLATEDWINDSKEW
    // Retail opt-in (row 0x00B990B0 UpdateBoneMatrixForWindSheer): FableWin.pdb
    // ?PeekInterpolatedWindSkewHistory@CEngineEnvironment@@QBEPBVC3DVector@@XZ, inline in retail (the address +0x31c).
    const C3DVector* PeekInterpolatedWindSkewHistory() const { return InterpolatedWindSkewHistory; }
#endif
    // The clamp is spelled as WorldFrameUpdate 0x00B52B30 spells its own (below the minimum: the minimum; above the maximum: the maximum).
''')
sub(H+'CEngineEnvironment.h','''    C3DVector GetClampedScaledNextWindVector(float scale, float min_speed, float max_speed) const {
''','''#ifdef FABLE_RETAIL_CENGINEENVIRONMENT_NEXT_WIND_FORCEINLINE
    // Retail opt-in (row 0x00B52B30): the same body, expanded there in retail (0x00B52D39..0x00B52DC1); plain `inline` leaves the call.
    FABLE_FORCEINLINE
#endif
    C3DVector GetClampedScaledNextWindVector(float scale, float min_speed, float max_speed) const {
''')

sub(H+'CPackedUIntArray.h','''    static unsigned long BitMasks[];                                 // 0x013979E8
#endif
''','''    static unsigned long BitMasks[];                                 // 0x013979E8
#ifdef FABLE_RETAIL_CPACKEDUINTARRAY_PACKARRAY
    // Retail opt-in (row 0x00A62C90, needs the block above): Ego_r.pdb and FableWin.pdb ?PackArray@CPackedUIntArray@@AAEXPBXKJK@Z
    // (private). Declaration only.
    void PackArray(const void* src_array, unsigned long src_bits, long src_stride, unsigned long count);   // 0x00A62C90
#endif
#endif
''')
