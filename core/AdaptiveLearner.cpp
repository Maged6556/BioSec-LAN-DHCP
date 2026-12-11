#include "AdaptiveLearner.hpp"
namespace biosec
{
    void AdaptiveLearner::observe(const DhcpPacket &p)
    {
        if (p.type != MsgType::Discover && p.type != MsgType::Request)
            return;
        auto &x = profiles_[p.frameMac];
        if (x.samples && p.timestamp > x.last)
        {
            double r = 1.0 / std::chrono::duration<double>(p.timestamp - x.last).count();
            x.rate = x.samples == 1 ? r : x.rate * .8 + r * .2;
        }
        x.last = p.timestamp;
        ++x.samples;
    }
    double AdaptiveLearner::baseline(const std::string &m) const
    {
        auto i = profiles_.find(m);
        return i == profiles_.end() ? 0 : i->second.rate;
    }
    std::size_t AdaptiveLearner::burstThreshold(const std::string &m) const { return baseline(m) > 5.0 ? 4U : 8U; }
}
