#include "ImmuneMemory.hpp"
#include <functional>
namespace biosec
{
    std::size_t AntigenHash::operator()(const AntigenTag &a) const
    {
        auto h = std::hash<std::string>{}(a.mac);
        h ^= std::hash<unsigned>{}(a.transactionId) + 0x9e3779b9 + (h << 6) + (h >> 2);
        h ^= std::hash<int>{}(static_cast<int>(a.type)) + 0x9e3779b9 + (h << 6) + (h >> 2);
        return h;
    }
    void ImmuneMemory::registerSelf(const std::string &m, const std::string &l, bool g)
    {
        cells_[m] = DeviceCell{m, l, true, false, 0};
        if (g)
            heartbeats_[m] = Clock::now();
    }
    bool ImmuneMemory::isSelf(const std::string &m) const { return cells_.count(m) != 0; }
    bool ImmuneMemory::isGateway(const std::string &m) const
    {
        auto i = cells_.find(m);
        return i != cells_.end() && i->second.label == "Gateway";
    }
    bool ImmuneMemory::verifyHeartbeat(const std::string &m, Clock::time_point n, std::chrono::milliseconds a)
    {
        auto i = heartbeats_.find(m);
        if (i == heartbeats_.end() || n < i->second || n - i->second > a)
            return false;
        i->second = n;
        return true;
    }
    bool ImmuneMemory::acceptOnce(const DhcpPacket &p) { return seen_.insert({p.frameMac, p.transactionId, p.type}).second; }
}
