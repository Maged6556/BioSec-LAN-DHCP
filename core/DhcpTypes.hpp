#pragma once
#include <chrono>
#include <cstddef>
#include <string>
#include <vector>
namespace biosec
{
    using Clock = std::chrono::steady_clock;
    enum class MsgType
    {
        Discover,
        Offer,
        Request,
        Ack,
        Nak,
        Release
    };
    inline std::string toString(MsgType t)
    {
        switch (t)
        {
        case MsgType::Discover:
            return "DISCOVER";
        case MsgType::Offer:
            return "OFFER";
        case MsgType::Request:
            return "REQUEST";
        case MsgType::Ack:
            return "ACK";
        case MsgType::Nak:
            return "NAK";
        case MsgType::Release:
            return "RELEASE";
        }
        return "?";
    }
    struct DhcpPacket
    {
        std::string frameMac, payloadMac, requestedIp, assignedIp;
        unsigned transactionId = 0;
        MsgType type = MsgType::Discover;
        Clock::time_point timestamp{};
        bool gateway = false;
    };
    struct DeviceCell
    {
        std::string mac, label;
        bool trusted = false, quarantined = false;
        double baselineRate = 0;
    };
    struct LeaseRecord
    {
        std::string mac, ip;
        Clock::time_point expiresAt{};
        bool active = false;
    };
    struct AlertEvent
    {
        Clock::time_point timestamp{};
        std::string severity, sourceMac, title, details;
        double score = 0;
    };
    struct TestResult
    {
        std::string name, description;
        bool passed = false;
        std::string outcome;
    };
    struct EngineSnapshot
    {
        std::vector<DeviceCell> devices;
        std::vector<LeaseRecord> leases;
        std::vector<AlertEvent> alerts;
        std::vector<std::string> packetLog;
        std::size_t blocked = 0, processed = 0, availableAddresses = 0;
    };
}
