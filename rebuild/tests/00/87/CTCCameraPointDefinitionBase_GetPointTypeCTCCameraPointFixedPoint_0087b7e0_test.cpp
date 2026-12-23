// Behaviour test for 0087b7e0 GetPointType<CTCCameraPointFixedDolly> const: type id 1 stores this and returns true, any other id returns false and leaves *out alone.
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

class CTCCameraPointFixedDolly : public CTCCameraPointDefinitionBase
{
public:
    enum { POINT_TYPE_ID = 1 };
    CTCCameraPointFixedDolly(long id) : CTCCameraPointDefinitionBase(id) {}
};

int main()
{
    CTCCameraPointFixedDolly hit(1), miss(1 + 1);
    const CTCCameraPointFixedDolly* out = 0;
    if (!hit.GetPointType(&out) || out != &hit) { std::printf("0087b7e0_TEST FAIL\n"); return 1; }
    out = 0;
    if (miss.GetPointType(&out) || out != 0) { std::printf("0087b7e0_TEST FAIL\n"); return 1; }
    std::printf("0087b7e0_TEST PASS\n");
    return 0;
}