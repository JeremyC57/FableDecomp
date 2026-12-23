// Behaviour test for 0087b9f0 GetPointType<CTCCameraPointTrack> const: type id 3 stores this and returns true, any other id returns false and leaves *out alone.
#include <cstdio>

class CTCCameraPointDefinitionBase
{
public:
    CTCCameraPointDefinitionBase(long id) : m_id(id) {}
    virtual ~CTCCameraPointDefinitionBase() {}
    virtual long GetPointTypeID() const { return m_id; }

    template <class T> bool GetPointType(const T** out) const
    {
        if (GetPointTypeID() == T::POINT_TYPE_ID)
        {
            *out = static_cast<const T*>(this);
            return true;
        }
        return false;
    }
    long m_id;
};

class CTCCameraPointTrack : public CTCCameraPointDefinitionBase
{
public:
    enum { POINT_TYPE_ID = 3 };
    CTCCameraPointTrack(long id) : CTCCameraPointDefinitionBase(id) {}
};

int main()
{
    CTCCameraPointTrack hit(3), miss(3 + 1);
    const CTCCameraPointTrack* out = 0;
    if (!hit.GetPointType(&out) || out != &hit) { std::printf("0087b9f0_TEST FAIL\n"); return 1; }
    out = 0;
    if (miss.GetPointType(&out) || out != 0) { std::printf("0087b9f0_TEST FAIL\n"); return 1; }
    std::printf("0087b9f0_TEST PASS\n");
    return 0;
}