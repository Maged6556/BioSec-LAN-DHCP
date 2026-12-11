#pragma once
#include "AdaptiveLearner.hpp"
#include "CytokineDefense.hpp"
#include "ImmuneMemory.hpp"
#include "PhagocytosisEngine.hpp"
#include <functional>
#include <unordered_set>
namespace biosec
{
    class BioSecDhcpEngine
    {
    public:
        using Observer = std::function<void(const EngineSnapshot &)>;
        BioSecDhcpEngine();
        void setObserver(Observer);
        void reset();
        void simulate(MsgType, const std::string &mac = "02:00:00:00:00:10", const std::string &payloadMac = "", const std::string &requestedIp = "");
        void runScenario(const std::string &);
        std::vector<TestResult> runAllScenarios();
        EngineSnapshot snapshot() const;
        const std::vector<TestResult> &lastResults() const { return results_; }

    private:
        void process(DhcpPacket);
        void publishLog(std::string);
        std::string allocate(const std::string &);
        void release(const std::string &);
        ImmuneMemory memory_;
        CytokineDefense cytokines_;
        PhagocytosisEngine phagocytosis_;
        AdaptiveLearner learner_;
        std::vector<LeaseRecord> leases_;
        std::vector<AlertEvent> alerts_;
        std::vector<std::string> log_;
        std::vector<TestResult> results_;
        std::unordered_set<std::string> quarantined_;
        Observer observer_;
        unsigned tx_ = 1000;
        std::size_t blocked_ = 0, processed_ = 0;
        Clock::time_point now_;
        std::vector<std::string> pool_;
    };
}
