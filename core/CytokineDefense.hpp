#pragma once
#include "DhcpTypes.hpp"
#include <deque>
#include <unordered_map>
namespace biosec
{
    struct DefenseDecision
    {
        bool allowed = true, spoof = false, throttled = false, starvation = false;
        std::string reason;
    };
    class CytokineDefense
    {
    public:
        DefenseDecision inspect(const DhcpPacket &, Clock::time_point, bool trusted);
        void setRateLimit(std::size_t n, std::chrono::milliseconds w)
        {
            limit_ = n;
            window_ = w;
        }

    private:
        std::unordered_map<std::string, std::deque<Clock::time_point>> requests_;
        std::size_t limit_ = 8;
        std::chrono::milliseconds window_{5000};
    };
}
