#include "BioSecDhcpEngine.hpp"
#include <algorithm>
#include <sstream>
namespace biosec
{
    BioSecDhcpEngine::BioSecDhcpEngine() : now_(Clock::now()), pool_{"192.168.10.100", "192.168.10.101", "192.168.10.102", "192.168.10.103", "192.168.10.104", "192.168.10.105", "192.168.10.106", "192.168.10.107", "192.168.10.108", "192.168.10.109"} { reset(); }
    void BioSecDhcpEngine::setObserver(Observer o) { observer_ = std::move(o); }
    void BioSecDhcpEngine::reset()
    {
        memory_ = ImmuneMemory{};
        cytokines_ = CytokineDefense{};
        learner_ = AdaptiveLearner{};
        leases_.clear();
        alerts_.clear();
        log_.clear();
        results_.clear();
        quarantined_.clear();
        blocked_ = processed_ = 0;
        tx_ = 1000;
        now_ = Clock::now();
        memory_.registerSelf("02:00:00:00:00:01", "Gateway", true);
        memory_.registerSelf("02:00:00:00:00:02", "DHCP Server");
        for (int i = 3; i < 8; ++i)
        {
            std::ostringstream m;
            m << "02:00:00:00:00:0" << i;
            memory_.registerSelf(m.str(), "Trusted Client");
        }
        publishLog("Engine reset. Gateway and DHCP server protected; pool contains 10 addresses.");
    }
    void BioSecDhcpEngine::publishLog(std::string s)
    {
        log_.push_back(std::move(s));
        if (log_.size() > 250)
            log_.erase(log_.begin());
        if (observer_)
            observer_(snapshot());
    }
    std::string BioSecDhcpEngine::allocate(const std::string &m)
    {
        auto existing = std::find_if(leases_.begin(), leases_.end(), [&](const LeaseRecord &l)
                                     { return l.mac == m && l.active; });
        if (existing != leases_.end())
            return existing->ip;
        for (const auto &ip : pool_)
        {
            auto i = std::find_if(leases_.begin(), leases_.end(), [&](const LeaseRecord &l)
                                  { return l.ip == ip && l.active; });
            if (i == leases_.end())
            {
                leases_.push_back({m, ip, now_ + std::chrono::hours(24), true});
                return ip;
            }
        }
        return {};
    }
    void BioSecDhcpEngine::release(const std::string &m)
    {
        for (auto &l : leases_)
            if (l.mac == m)
                l.active = false;
    }
    void BioSecDhcpEngine::simulate(MsgType t, const std::string &m, const std::string &payload, const std::string &ip)
    {
        DhcpPacket p;
        p.frameMac = m;
        p.payloadMac = payload.empty() ? m : payload;
        p.type = t;
        p.requestedIp = ip;
        p.transactionId = tx_++;
        p.timestamp = now_ += std::chrono::milliseconds(150);
        process(p);
    }
    void BioSecDhcpEngine::process(DhcpPacket p)
    {
        ++processed_;
        if (quarantined_.count(p.frameMac))
        {
            ++blocked_;
            publishLog("QUARANTINE  DHCP message from " + p.frameMac + " suppressed by virtual quarantine zone.");
            return;
        }
        bool known = memory_.isSelf(p.frameMac);
        cytokines_.setRateLimit(learner_.burstThreshold(p.frameMac), std::chrono::seconds(5));
        auto d = cytokines_.inspect(p, p.timestamp, known);
        bool replay = !memory_.acceptOnce(p);
        double score = phagocytosis_.score(p, d.spoof, d.throttled, replay, known);
        if (!d.allowed || replay)
        {
            ++blocked_;
            const bool gateway = memory_.isGateway(p.frameMac);
            const std::string severity = (gateway || phagocytosis_.shouldQuarantine(score)) ? "CRITICAL" : "WARNING";
            const std::string title = replay ? "Replay packet blocked" : "Anomalous DHCP traffic";
            alerts_.push_back({p.timestamp, severity, p.frameMac, title, d.reason.empty() ? "Duplicate transaction antigen" : d.reason, score});
            publishLog("ALERT " + severity + ": " + title + " from " + p.frameMac + ".");
            if (!gateway && phagocytosis_.shouldQuarantine(score))
            {
                quarantined_.insert(p.frameMac);
                publishLog("BROADCAST  Internal alert: " + p.frameMac + " added to virtual quarantine zone.");
            }
            publishLog("BLOCK  " + toString(p.type) + " from " + p.frameMac + " — " + (d.reason.empty() ? "duplicate transaction antigen" : d.reason));
            return;
        }
        learner_.observe(p);
        std::string response;
        switch (p.type)
        {
        case MsgType::Discover:
        {
            auto a = allocate(p.frameMac);
            response = a.empty() ? "NAK (pool exhausted)" : "OFFER " + a;
            break;
        }
        case MsgType::Request:
        {
            auto i = std::find_if(leases_.begin(), leases_.end(), [&](const LeaseRecord &l)
                                  { return l.mac == p.frameMac && l.active && (p.requestedIp.empty() || l.ip == p.requestedIp); });
            if (i != leases_.end())
                response = "ACK " + i->ip;
            else if (!p.requestedIp.empty())
                response = "NAK (requested address is not leased to this client)";
            else
            {
                auto a = allocate(p.frameMac);
                response = a.empty() ? "NAK (pool exhausted)" : "ACK " + a;
            }
            break;
        }
        case MsgType::Release:
            release(p.frameMac);
            response = "RELEASE accepted; lease returned";
            break;
        case MsgType::Offer:
            response = "OFFER observed";
            break;
        case MsgType::Ack:
            response = "ACK observed";
            break;
        case MsgType::Nak:
            response = "NAK observed";
            break;
        }
        publishLog("ALLOW  " + toString(p.type) + " from " + p.frameMac + " → " + response);
    }
    EngineSnapshot BioSecDhcpEngine::snapshot() const
    {
        EngineSnapshot s;
        for (const auto &c : memory_.cells())
            s.devices.push_back(c.second);
        s.leases = leases_;
        s.alerts = alerts_;
        s.packetLog = log_;
        s.blocked = blocked_;
        s.processed = processed_;
        std::size_t used = 0;
        for (const auto &l : leases_)
            if (l.active)
                ++used;
        s.availableAddresses = pool_.size() - std::min(pool_.size(), used);
        return s;
    }
    void BioSecDhcpEngine::runScenario(const std::string &n)
    {
        reset();
        bool pass = false;
        std::string result;
        const std::string u = "02:AA:BB:CC:DD:01";
        if (n == "Normal DHCP handshake")
        {
            const std::string trusted = "02:00:00:00:00:03";
            simulate(MsgType::Discover, trusted);
            simulate(MsgType::Request, trusted);
            pass = snapshot().availableAddresses == 9;
            result = "Trusted client completed address allocation.";
        }
        else if (n == "DHCP starvation burst")
        {
            for (int i = 0; i < 14; ++i)
                simulate(MsgType::Discover, u);
            pass = blocked_ > 0;
            result = "Burst requests throttled; pool pressure contained.";
        }
        else if (n == "Frame/payload MAC spoofing")
        {
            simulate(MsgType::Discover, u, "02:AA:BB:CC:DD:99");
            pass = blocked_ == 1;
            result = "Mismatched source identity rejected.";
        }
        else if (n == "Gateway preservation")
        {
            simulate(MsgType::Discover, "02:00:00:00:00:01", "02:FF:FF:FF:FF:FF");
            pass = blocked_ == 1;
            result = "Spoofed gateway frame rejected; gateway cell retained.";
        }
        else if (n == "Lease release and reuse")
        {
            simulate(MsgType::Discover);
            auto first = leases_.back().ip;
            simulate(MsgType::Release);
            simulate(MsgType::Discover);
            pass = leases_.back().ip == first;
            result = "Released address became available for reuse.";
        }
        else if (n == "Unknown client admission")
        {
            simulate(MsgType::Discover, u);
            pass = processed_ == 1 && blocked_ == 0;
            result = "First well-formed request admitted and learned.";
        }
        else if (n == "Replay resistance")
        {
            DhcpPacket p;
            p.frameMac = u;
            p.payloadMac = u;
            p.type = MsgType::Discover;
            p.transactionId = 42;
            p.timestamp = now_ += std::chrono::milliseconds(100);
            process(p);
            process(p);
            pass = blocked_ == 1;
            result = "Repeated DHCP transaction antigen blocked.";
        }
        results_.push_back({n, "Built-in offline DHCP defense scenario", pass, result});
        publishLog("SCENARIO  " + n + " — " + (pass ? "PASS" : "FAIL") + ": " + result);
    }
    std::vector<TestResult> BioSecDhcpEngine::runAllScenarios()
    {
        std::vector<TestResult> all;
        std::vector<std::string> ns = {"Normal DHCP handshake", "DHCP starvation burst", "Frame/payload MAC spoofing", "Gateway preservation", "Lease release and reuse", "Unknown client admission", "Replay resistance"};
        for (const auto &n : ns)
        {
            runScenario(n);
            all.push_back(results_.back());
        }
        results_ = all;
        return results_;
    }
}
