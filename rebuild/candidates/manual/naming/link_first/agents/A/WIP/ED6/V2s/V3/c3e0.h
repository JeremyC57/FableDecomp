static Play a, b;
static int Lap(const char* first, int pages, int block1, int block2, int half2 = 0)
{
    Set(a, OPEN, first, pages, 10.0f, block1, 0.5f); Set(b, READY, "a", 0, 300.0f, block2, 0.25f); b.Half = half2; g_play[0] = &a; g_play[1] = &b; g_wrong = g_shown = g_order = 0;
    return ov_crosslap(&a.F, &b.F);
}
static bool RowObject()
{
    Set(a, OPEN, "", 0, 0, 16, 0); Set(b, OPEN - 1, "", 0, 0, 16, 0); g_play[0] = &a; g_play[1] = &b;
    if (ov_crosslap(&a.F, &a.F) != 0 || ov_crosslap(&a.F, &b.F) != OV_EINVAL || ov_crosslap(&b.F, &a.F) != OV_EINVAL) return false;
    // the first file opens its decoder (a hole is passed over), then gives eight samples from three packets on two pages
    if (Lap("haa.a", 2, 16, 8) != 0 || a.F.State != READY || a.Inits != 1 || a.Ins != 2 || a.Waiting != 1 || a.At != 8 || b.Waiting != 3) return false;
    if (!Spliced(b, a, 0, 4, 0.0625f) || g_shown != 2 || g_order != 1616) return false;             // the shorter window, of the second file
    if (Lap("haa.a", 2, 8, 16) != 0 || !Spliced(b, a, 0, 4, 0.25f) || g_order != 808) return false; // the shorter window, of the first file
    if (Lap("haa.a", 2, 16, 8, 1) != 0 || !Spliced(b, a, 0, 2, 0.0625f) || g_order != 1616) return false;    // the second file at half rate
    Lap("h", 1, 16, 8);                                                                             // no packet: the samples come from the last block
    for (int i = 0; i < 4; ++i) if (b.Lap[0][i] != (1000.0f + i) * 0.0625f + (1000.0f + i) * 0.9375f) return false;
    if (Lap("", 0, 16, 8) != OV_EOF || a.F.State != OPEN) return false;                             // no page at all
    Set(a, OPEN, "", 1, 0, 16, 0); a.PageSerial = 8; if (ov_crosslap(&a.F, &b.F) != OV_EBADLINK) return false;      // a page of no known stream
    Set(a, READY, "aaa", 0, 0, 16, 0); Set(b, READY, "h.", 0, 0, 8, 0); if (ov_crosslap(&a.F, &b.F) != OV_EOF || a.At != 0) return false; // the second file ends
    return !g_wrong;
}
