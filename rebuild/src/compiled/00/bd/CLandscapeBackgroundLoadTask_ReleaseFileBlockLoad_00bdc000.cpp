// CEngineLandscapeMap::ReleaseFileBlockLoad  @ 0x00bdc000
// Leaf: ?ReleaseFileBlockLoad@CEngineLandscapeMap@@QAEXXZ
// Cleanup: the token respell names this row's local class model CEngineLandscapeMap, which has a shared header
//   (engine/CEngineLandscapeMap.h); owner decision b8b2bf130d 'allow, mark for cleanup', listed in LOCAL_MODEL_CLEANUP.tsv. Port onto
//   the shared header later.
// Name fix (PB1, kit PB1_TOKRESP_2): self respelt by token rename from ?ReleaseFileBlockLoad@CLandscapeBackgroundLoadTask@@QAEXXZ to
//   ?ReleaseFileBlockLoad@CEngineLandscapeMap@@QAEXXZ, the spelling the landed caller 0x00BDC180 binds here.
//   ?ReleaseFileBlockLoad@CLandscapeBackgroundLoadTask@@QAEXXZ is proven at 0x00BF6410 (agree_pdb), so here it is a propagated label; no PDB
//   or map name for this address: the cheaper edit takes the caller-bound spelling (other candidate: none). Rename-only: the object is bit-
//   identical apart from the symbol name.

class CEngineStaticMapFileBlockManager
{ public:
public:
    void ReleaseRequest(long);   // 0x00BE0400
};

struct CEngineLandscapeMap
{
	char pad00[0x20];
	CEngineStaticMapFileBlockManager* manager;   // +0x20
	char pad24[0x30 - 0x24];
	int  fileHandle;              // +0x30
	char pad34[0x5e - 0x34];
	char loaded;                  // +0x5e

	void ReleaseFileBlockLoad();
};

void CEngineLandscapeMap::ReleaseFileBlockLoad()
{
	if (this->loaded)
	{
		this->manager->ReleaseRequest(this->fileHandle);
		this->loaded = 0;
	}
}
