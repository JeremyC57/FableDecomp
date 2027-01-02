static Play a;
static bool RowObject()
{
    g_play[0] = &a; g_play[1] = 0; g_seekResult = 0;
    Set(a, OPEN - 1, "", 0, 0, 16, 0); if (ov_time_seek_page_lap(&a.F, 2.5) != OV_EINVAL) return false;
    Set(a, OPEN, "", 0, 0, 16, 0); g_seekFile = 0; if (ov_time_seek_page_lap(&a.F, 2.5) != OV_EOF || g_seekFile) return false;
    Set(a, READY, "aaaha", 0, 10.0f, 16, 0.5f); g_wrong = 0;                                     // eight samples are kept, then the seek, then one packet
    if (ov_time_seek_page_lap(&a.F, 2.5) != 0 || g_seekFile != &a.F || g_seekTo != 2.5 || a.Waiting != 3 || a.At != 8 || *a.Script || !Spliced(a, a, 0, 8, 0.25f)) return false;
    Set(a, READY, "aaaha", 0, 10.0f, 16, 0.5f); a.NextBlock = 6;                                  // the block after the seek is the smaller one
    if (ov_time_seek_page_lap(&a.F, 2.5) != 0 || a.At != 8 || !Spliced(a, a, 0, 3, 0.25f)) return false;
    Set(a, OPEN, "haaa.a", 2, 10.0f, 16, 0.5f); a.Half = 1;                                       // half rate: four samples
    if (ov_time_seek_page_lap(&a.F, -1.0) != 0 || g_seekTo != -1.0 || a.Inits != 1 || a.At != 4 || !Spliced(a, a, 0, 4, 0.25f)) return false;
    Set(a, READY, "aaaa", 0, 10.0f, 16, 0.5f); g_seekResult = -138; if (ov_time_seek_page_lap(&a.F, 2.5) != -138 || a.Lap[0][0] != 1000.0f || a.Script[0] != 'a') return false;    // the seek fails
    g_seekResult = 0; Set(a, READY, "aaa", 0, 10.0f, 16, 0.5f); if (ov_time_seek_page_lap(&a.F, 2.5) != OV_EOF || a.Lap[0][0] != 1000.0f) return false;                        // nothing after the seek
    return !g_wrong;
}
