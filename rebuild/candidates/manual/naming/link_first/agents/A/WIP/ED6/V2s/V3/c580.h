static Play a;
static bool RowObject()
{
    g_play[0] = &a; g_play[1] = 0;
    Set(a, OPEN - 1, "", 0, 0, 16, 0); if (ov_raw_seek_lap(&a.F, 5) != OV_EINVAL) return false;
    Set(a, OPEN, "", 0, 0, 16, 0); if (ov_raw_seek_lap(&a.F, 5) != OV_EOF) return false;
    // eight samples are kept, the seek starts the decoder again and finds the position 90 - 20, then one packet fills the buffer
    Set(a, READY, "aaaha", 1, 10.0f, 16, 0.5f); g_work = ".g"; g_wrong = 0;
    if (ov_raw_seek_lap(&a.F, 40) != 0 || a.Restarts != 1 || a.F.PcmOffset != 70 || a.Ins != 1 || a.Waiting != 3 || a.At != 8 || *a.Script || *g_work) return false;
    if (!Spliced(a, a, 0, 8, 0.25f)) return false;
    Set(a, READY, "aaaha", 1, 10.0f, 16, 0.5f); a.NextBlock = 6; g_work = ".g"; g_wrong = 0;      // the block after the seek is the smaller one
    if (ov_raw_seek_lap(&a.F, 40) != 0 || a.At != 8 || !Spliced(a, a, 0, 3, 0.25f)) return false;
    Set(a, OPEN, "haaa.a", 3, 10.0f, 16, 0.5f); a.Half = 1; g_work = ".g"; g_wrong = 0;           // half rate: four samples
    if (ov_raw_seek_lap(&a.F, 40) != 0 || a.Inits != 1 || a.At != 4 || !Spliced(a, a, 0, 4, 0.25f)) return false;
    Set(a, READY, "aaa", 0, 10.0f, 16, 0.5f); g_work = ""; if (ov_raw_seek_lap(&a.F, 2000) != OV_EINVAL || a.Lap[0][0] != 1000.0f || a.Restarts) return false;   // behind the end
    Set(a, READY, "aaa", 1, 10.0f, 16, 0.5f); g_work = ".g"; if (ov_raw_seek_lap(&a.F, 40) != OV_EOF || a.Restarts != 1 || a.Lap[0][0] != 1000.0f) return false; // nothing after the seek
    return !g_wrong;
}
