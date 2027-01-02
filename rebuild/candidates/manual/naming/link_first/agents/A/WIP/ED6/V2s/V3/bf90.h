static Play a, b;
// every sample of the second file's buffer after the splice; window values are powers of two, so the numbers are exact
static bool Case(int channels1, int channels2, int block1, int block2)
{
    int c, i, n1 = block1 / 2, n2 = block2 / 2, n = n1 > n2 ? n2 : n1; g_wrong = g_shown = 0; g_play[0] = &a; g_play[1] = &b;
    Set(a, READY, "aaaaaaa", 0, 10.0f, block1, 0); Set(b, READY, "a", 0, 300.0f, block2, 0); a.I.Channels = channels1; b.I.Channels = channels2;
    for (i = 0; i < 16; ++i) { a.Window[i] = 1.0f / (1 << (i % 3)); b.Window[i] = 1.0f / (2 << (i % 3)); }
    if (ov_crosslap(&a.F, &b.F) != 0 || g_shown != 2 || a.At != n1) return false;
    const float* window = n1 > n2 ? b.Window : a.Window;
    for (c = 0; c < 2; ++c) for (i = 0; i < 16; ++i) {
        float want = 1000.0f * (c + 1) + i, ww = window[i] * window[i];
        if (c < channels2 && i < n) want = want * ww + (c < channels1 ? (10.0f + 100.0f * c + i) * (1.0f - ww) : 0.0f);
        if (b.Lap[c][i] != want) return false;
    }
    return !g_wrong;
}
static bool RowObject()
{
    for (int block1 = 2; block1 <= 32; block1 += 2) for (int block2 = 2; block2 <= 32; block2 += 6)
        if (!Case(2, 2, block1, block2) || !Case(1, 2, block1, block2) || !Case(2, 1, block1, block2)) return false;
    return true;
}
