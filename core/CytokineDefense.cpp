#include "CytokineDefense.hpp"
namespace biosec
{
    DefenseDecision CytokineDefense::inspect(const DhcpPacket &p, Clock::time_point n, bool trusted)
    {
        DefenseDecision d;
        if (p.frameMac.empty() || p.payloadMac.empty() || p.frameMac != p.payloadMac)
        {
            d.allowed = false;
            d.spoof = true;
            d.reason = "Ethernet source MAC differs from DHCP client identifier";
            return d;
        }
        if (p.type != MsgType::Discover && p.type != MsgType::Request && p.type != MsgType::Release)
            return d;
        auto &q = requests_[p.frameMac];
        while (!q.empty() && (n < q.front() || n - q.front() > window_))
            q.pop_front();
        q.push_back(n);
        if (!trusted && q.size() > limit_)
        {
            d.allowed = false;
            d.throttled = d.starvation = true;
            d.reason = "DHCP request burst exceeds sliding-window limit";
        }
        return d;
    }
}
