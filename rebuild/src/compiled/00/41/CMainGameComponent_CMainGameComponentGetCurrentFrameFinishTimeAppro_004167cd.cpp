// Leaf: ?GetCurrentFrameFinishTimeApproximation@CMainGameComponent@@QAENXZ
// Size mode: 0x004167CD is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
class CMainGameComponent
{
public:
    double GetSmoothedFrameTime() const;
    double GetCurrentFrameFinishTimeApproximation();
    char pad[0x58];
    double m_frameFinishOffset;
};

double CMainGameComponent::GetCurrentFrameFinishTimeApproximation()
{
    return GetSmoothedFrameTime() + m_frameFinishOffset;
}