#pragma once
#include "DhcpTypes.hpp"
namespace biosec
{
    class PhagocytosisEngine
    {
    public:
        double score(const DhcpPacket &, bool, bool, bool, bool) const;
        bool shouldQuarantine(double s) const { return s >= .55; }
    };
}
