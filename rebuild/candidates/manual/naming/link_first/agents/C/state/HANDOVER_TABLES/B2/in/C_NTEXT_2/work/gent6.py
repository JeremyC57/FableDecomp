SECOND='// How many bytes the function takes off the stack: the second argument is pushed before the call, so it only arrives when the function leaves the stack as it should.\nstatic long Second(long, long value) { return value; }\n'
t('006a73f0','the answer of NCreatureMode for the thing','''
    char filter; for (int k = 0; k < 2; ++k) { g_answer = k != 0; CHECK((*(const CThingFilter_IsIncapacitated*)&filter)(*(const CThing*)0x44) == (k != 0)); WAS 'i', 0x44); END; }
    FILL; CHECK(Second((*(const CThingFilter_IsIncapacitated*)&filter)(*(const CThing*)0x44), 0x1234) == 0x1234); WAS 'i', 0x44); END;
''',{'NCreatureMode::IsIncapacitated':"{ Did('i', (long)&a0); return g_answer; }"},pre='static bool g_answer;\n'+SECOND)
t('006baa40','the faction is built in the place and the place comes back','''
    long p[2] = { 0x51, 0x52 }; CHECK(new (p) CPersistTraits<CFaction> == (CPersistTraits<CFaction>*)p); WAS 'f', (long)p); END; CHECK(p[0] == 0x51 && p[1] == 0x52);
''',{'CFaction::CFaction':"{ Did('f', (long)this); }"})
t('006d3a30','the number of the pairs, then the string and the number of each; the texts that the debug build used come and go','''
    long v[4][2] = { { 1, 0x101 }, { 2, 0x102 }, { 3, 0x103 }, { 4, 0x104 } }, list[3]; for (int len = 0; len < 4; ++len) {
        list[0] = (long)v; list[1] = (long)(v + len); list[2] = (long)(v + 4); FILL; GFSerialiseVectorBinaryOut<std::pair<CCharString, long> >(*(CDataOutputStream*)0x10, *(std::vector<std::pair<CCharString, long> >*)list);
        WAS 'c', 0, -1); WAS 'k'); WAS '~'); WAS 'n', 0x10, len); for (int i = 0; i < len; ++i) { WAS 's', 0x10, (long)v[i]); WAS 'n', 0x10, 0x101 + i); } WAS '~'); END; }
''',{'CDataOutputStream::WriteSLONG':"{ Did('n', (long)this, a0); }",'CDataOutputStream::WriteNullTerminatedString':"{ Did('s', (long)this, (long)&a0); }",'CCharString::~CCharString':"{ if (g_text[0] != this && g_text[1] != this) ++g_bad; Did('~'); }",
 'CCharString::CCharString(class CCharString const &)':"{ if (g_text[0] != &a0) ++g_bad; g_text[1] = this; Did('k'); }",'CCharString::CCharString(char const *, long)':"{ g_text[0] = this; Did('c', *a0, a1); }"},{'CCharString':'long v;'},pre='static const void* g_text[2];\n')
t('006dd740','nothing is touched','''
    long trophy[8]; memset(trophy, 0x55, sizeof trophy); FILL; ((CTCTrophy*)trophy)->OnShowTrophyFinishAction(*(CThing*)0x44); END; for (int i = 0; i < 8; ++i) CHECK(trophy[i] == 0x55555555);
    union { void (CTCTrophy::*Row)(CThing&); long (CTCTrophy::*Value)(CThing&); } call; call.Row = &CTCTrophy::OnShowTrophyFinishAction;   // called for a value, so that the call stands between the pushes
    FILL; CHECK(Second((((CTCTrophy*)trophy)->*call.Value)(*(CThing*)0x44), 0x1234) == 0x1234); END;
''',pre=SECOND)
t('0071fdf0','both layers of 0x18 bytes change places, the first through a copy; what stands beside them stays','''
    typedef std::pair<long, CTCHeroMorph::CTextureLayer> P; long v[3][6]; int i; for (i = 0; i < 18; ++i) v[0][i] = 100 + i; FILL; std::swap<P>(*(P*)v[0], *(P*)v[2]); for (i = 0; i < 6; ++i) CHECK(v[0][i] == 112 + i && v[1][i] == 106 + i && v[2][i] == 100 + i); CHECK(g_from == v[0] + 2);
''',{'CCompositeBlendDesc::CCompositeBlendDesc':"{ g_from = (const long*)&a0; memcpy(this, &a0, 16); }"},pre='static const long* g_from;\n')
t('007283f0','the morph set is updated','''
    FILL; ((CTCRandomAppearanceMorph*)0x44)->UpdateDecapitationStatus(); WAS 'u', 0x44); END;
''',{'CTCRandomAppearanceMorph::UpdateMorphSet':"{ Did('u', (long)this); }"})
t('0072a840','nothing is touched','''
    long abilities[8]; memset(abilities, 0x55, sizeof abilities); FILL; ((CTCSpecialAbilities*)abilities)->AddHarvestedSoul(); END; for (int i = 0; i < 8; ++i) CHECK(abilities[i] == 0x55555555);
''')
t('0072dd10','the selection is reported as not handled','''
    char handled[3] = { 1, 1, 1 }; FILL; ((CTCInventoryMagic*)0x44)->CTCInventoryMagic::OnItemSelected(7, *(bool*)(handled + 1)); CHECK(handled[0] == 1 && handled[1] == 0 && handled[2] == 1);
''')
t('005bba28','the store is freed when there is one, then the vector for bit 0 of the flag only; the place comes back','''
    TDelete row = Address(); long v[3]; int k; for (k = 0; k < 4; ++k) { v[0] = 0x44; v[1] = 0x48; v[2] = 0x4c; CHECK(row(v, 0, k) == v); WAS 'f', 0x44); if (k & 1) WAS 'd', (long)v); END; v[0] = 0; CHECK(row(v, 0, k) == v); if (k & 1) WAS 'd', (long)v); END; CHECK(v[1] == 0x48 && v[2] == 0x4c); }
''',D,pre=FREE,post='typedef std::vector<std::pair<long, long> > V;\n'+FIND('V'))
t('0058148d','the key goes out of the map at +0x18, then the speed is worked out again','''
    FILL; ((CTCHaste*)0x1000)->UnsetActionSpeedMultiplier((void*)0x44); WAS 'e', 0x1018, 0x44); WAS 'u', 0x1000); END;
''',{'std::_Rb_tree::erase':"{ Did('e', (long)this, (long)a0); return 1; }",'CTCHaste::UpdateActionSpeedMultiplier':"{ Did('u', (long)this); }"})
t('00689370','the next whole number below, for whole and broken numbers on both sides of 0','''
    static const float v[9][2] = { { 1.25f, 1 }, { -1.75f, -2 }, { 3, 3 }, { -3, -3 }, { 0.9999f, 0 }, { -0.5f, -1 }, { 100.99f, 100 }, { 0, 0 }, { 8388607.5f, 8388607 } }; for (int i = 0; i < 9; ++i) CHECK(floor(v[i][0]) == v[i][1]);
''')
t('005bc29e','the morph set of every pair of 0x18 bytes is destroyed, first to last; nothing is freed; an empty range does nothing','''
    typedef std::pair<NGraphicAppearance::CMeshInfo, CEngineTextureMorphSet> E; const std::__false_type& tag = *(std::__false_type*)0; long v[4][6]; memset(v, 0, sizeof v); FILL; std::__destroy_aux<E*>((E*)v, (E*)v, tag); END; FILL; std::__destroy_aux<E*>((E*)v, (E*)(v + 3), tag); for (int i = 0; i < 3; ++i) WAS 'v', (long)(v[i] + 3)); END;
''',dict(D,**{'std::vector::~vector':"{ Did('v', (long)this); }"}))
RANGE="typedef CParticleConstraintDebugLine E; const std::__false_type& tag = *(std::__false_type*)0; "
t('00ae4ea0','for ranges of 0 to 4 elements of three words: every word arrives, what stands beside them and the source stay, the end of the new range comes back; a null place gets nothing','\n    '+RANGE+'''long from[6][3], to[6][3]; int len, i;
    for (len = 0; len < 5; ++len) {
        for (i = 0; i < 18; ++i) { from[0][i] = 100 + i; to[0][i] = 0x55; }
        FILL; E* end = std::__uninitialized_copy<E*, E*>((E*)from[1], (E*)from[1 + len], (E*)to[1], tag); CHECK(end == (E*)to[1 + len]);
        for (i = 0; i < 18; ++i) CHECK(from[0][i] == 100 + i && to[0][i] == (i >= 3 && i < 3 + len * 3 ? 100 + i : 0x55));
    }
    FILL; CHECK(std::__uninitialized_copy<E*, E*>((E*)from[1], (E*)from[2], (E*)0, tag) == (E*)12);
''')
t('00ae4ee0','0 to 4 copies of an element of three words: every word arrives, what stands beside them and the element stay, the end of the new range comes back; a null place gets nothing','\n    '+RANGE+'''long value[3], to[6][3]; int count, i;
    for (count = 0; count < 5; ++count) {
        for (i = 0; i < 18; ++i) to[0][i] = 0x55; for (i = 0; i < 3; ++i) value[i] = 0x700 + i;
        FILL; E* end = std::__uninitialized_fill_n<E*, unsigned int, E>((E*)to[1], count, *(const E*)value, tag); CHECK(end == (E*)to[1 + count]);
        for (i = 0; i < 18; ++i) CHECK(to[0][i] == (i >= 3 && i < 3 + count * 3 ? 0x700 + i % 3 : 0x55)); for (i = 0; i < 3; ++i) CHECK(value[i] == 0x700 + i);
    }
    FILL; CHECK(std::__uninitialized_fill_n<E*, unsigned int, E>((E*)0, 1, *(const E*)value, tag) == (E*)12);
''')
