#pragma once
#include "DhcpTypes.hpp"
#include <unordered_map>
namespace biosec
{
    class AdaptiveLearner
    {
    public:
        void observe(const DhcpPacket &);
        double baseline(const std::string &) const;
        std::size_t burstThreshold(const std::string &) const;

    private:
        struct Profile
        {
            std::size_t samples = 0;
            double rate = 0;
            Clock::time_point last{};
        };
        std::unordered_map<std::string, Profile> profiles_;
    };
}
