#pragma once
#include "DhcpTypes.hpp"
#include <unordered_map>
#include <unordered_set>
namespace biosec
{
    struct AntigenTag
    {
        std::string mac;
        unsigned transactionId = 0;
        MsgType type = MsgType::Discover;
        bool operator==(const AntigenTag &o) const { return mac == o.mac && transactionId == o.transactionId && type == o.type; }
    };
    struct AntigenHash
    {
        std::size_t operator()(const AntigenTag &) const;
    };
    class ImmuneMemory
    {
    public:
        void registerSelf(const std::string &, const std::string &, bool gateway = false);
        bool isSelf(const std::string &) const;
        bool isGateway(const std::string &) const;
        bool verifyHeartbeat(const std::string &, Clock::time_point, std::chrono::milliseconds maxAge = std::chrono::seconds(30));
        bool acceptOnce(const DhcpPacket &);
        const std::unordered_map<std::string, DeviceCell> &cells() const { return cells_; }

    private:
        std::unordered_map<std::string, DeviceCell> cells_;
        std::unordered_map<std::string, Clock::time_point> heartbeats_;
        std::unordered_set<AntigenTag, AntigenHash> seen_;
    };
}
