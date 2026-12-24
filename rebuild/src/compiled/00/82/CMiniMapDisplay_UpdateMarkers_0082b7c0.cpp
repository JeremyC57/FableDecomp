// Leaf: ?UpdateMarkers@CMiniMapDisplay@@QAEX_N@Z
class CMiniMapDisplay { public:
    char pad[0xbc];
    unsigned char dirtyFlag;
    void UpdateMarkersNow();
    void UpdateMarkers(bool immediate);
};

void CMiniMapDisplay::UpdateMarkers(bool immediate)
{
    if (immediate)
        UpdateMarkersNow();
    else
        this->dirtyFlag = 1;
}