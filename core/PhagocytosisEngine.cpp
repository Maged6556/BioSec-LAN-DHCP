#include "PhagocytosisEngine.hpp"
#include <algorithm>
namespace biosec
{
    double PhagocytosisEngine::score(const DhcpPacket &, bool s, bool t, bool r, bool k) const { return std::min(1.0, (s ? .62 : 0.0) + (t ? .48 : 0.0) + (r ? .55 : 0.0) + (k ? 0.0 : .12)); }
}
