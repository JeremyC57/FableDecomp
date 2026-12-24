// CCoda2DSource::CreateParams on the row's own source: one entry with the speaker's bit for each output speaker, only for the lists that the caps ask for.
#include <stdio.h>
#include <string.h>
#define private public
#include "../src/compiled/00/c4/C2DAudioObject_InitSpeakerMaps_00c448d0.cpp"
#undef private
_CCAPS g_SalCaps;
template <class V> static V& At(void* object, int offset) { return *(V*)((char*)object + offset); }
int main()
{
    static double memory[80]; CCoda2DSource* source = (CCoda2DSource*)memory;
    g_SalCaps.nSpeakers = 3; g_SalCaps.ffSpeakers = 0x2c;                       // the bits 4, 8 and 0x20
    source->m_SpeakerLevels.nSpeakers = 77; At<unsigned int>(memory, 0x0c) = 0x40000;
    int ok = source->CreateParams();
    ok &= source->m_2D.pSpeakerGains == &source->m_SpeakerGains && source->m_SpeakerGains.nSpeakers == 3;
    ok &= source->m_2D.pSpeakerLevels == 0 && source->m_SpeakerLevels.nSpeakers == 77;
    ok &= source->m_SpeakerGain[0].id == 4 && source->m_SpeakerGain[1].id == 8 && source->m_SpeakerGain[2].id == 0x20 && source->m_SpeakerGain[3].id == 0;
    ok &= source->m_SpeakerGain[0].fGain == 1.0f && source->m_SpeakerGain[2].fGain == 1.0f;
    At<unsigned int>(memory, 0x0c) = 0x20000; source->m_SpeakerLevel[1].iLevel = -5;
    ok &= source->CreateParams();
    ok &= source->m_2D.pSpeakerLevels == &source->m_SpeakerLevels && source->m_SpeakerLevels.nSpeakers == 3;
    ok &= source->m_SpeakerLevel[1].id == 8 && source->m_SpeakerLevel[1].iLevel == 0 && source->m_SpeakerLevel[2].id == 0x20;
    if (!ok) { printf("00c448d0_TEST FAIL\n"); return 1; }
    printf("00c448d0_TEST PASS\n"); return 0;
}
