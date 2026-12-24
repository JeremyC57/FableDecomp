// Leaf: ?GetCurrentFrameFinishTimeApproximation@CMainGameComponent@@QAENXZ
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