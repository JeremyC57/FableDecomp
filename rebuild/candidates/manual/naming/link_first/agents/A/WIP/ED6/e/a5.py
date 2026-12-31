import sys; sys.path.insert(0,'.')
from hd import new,hd; from ed import ed
S='w/06'
for r in('00435530','0069e980'):
    pass
ed(S,'00435530',('g_LightsDrawnThisFrame / g_RenderThrottle*_013b86xx are landed spellings;','g_LightsDrawnThisFrame is the landed spelling;'),
('extern unsigned char g_RenderThrottleEnabled_013b860c;                   // 0x013B860C (landed spelling)','extern bool GRenderOnlyWhenRecordingMovie;                               // 0x013B860C ?GRenderOnlyWhenRecordingMovie@@3_NA (Ego_d.pdb)'),
('extern unsigned char g_RenderThrottlePaused_013b8629;                    // 0x013B8629 (landed spelling)','extern bool GRecordMovie;                                                // 0x013B8629 ?GRecordMovie@@3_NA (Ego_d.pdb)'),
('g_RenderThrottleEnabled_013b860c','GRenderOnlyWhenRecordingMovie'),('g_RenderThrottlePaused_013b8629','GRecordMovie'))
ed(S,'0069e980',('extern unsigned char g_RenderThrottleEnabled_013b860c;','extern bool GRenderOnlyWhenRecordingMovie;   // 0x013B860C ?GRenderOnlyWhenRecordingMovie@@3_NA (Ego_d.pdb)'),
('extern unsigned char g_RenderThrottlePaused_013b8629;','extern bool GRecordMovie;                    // 0x013B8629 ?GRecordMovie@@3_NA (Ego_d.pdb)'),
('g_RenderThrottleEnabled_013b860c','GRenderOnlyWhenRecordingMovie'),('g_RenderThrottlePaused_013b8629','GRecordMovie'),
('    void UpdateCameraMovementInfo(const CCamera&);\n','protected:\n    void UpdateCameraMovementInfo(const CCamera&);   // 0x0069E870\npublic:\n'),
('extern CRenderManagerCore* g_RenderManagerCore_013b8384;','class CRenderManager;\nextern CRenderManager* GPRenderManager;      // 0x013B8384 ?GPRenderManager@@3PAVCRenderManager@@A'),
('g_RenderManagerCore_013b8384->','((CRenderManagerCore*)GPRenderManager)->'))
