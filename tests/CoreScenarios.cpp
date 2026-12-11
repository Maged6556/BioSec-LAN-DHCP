#include "BioSecDhcpEngine.hpp"
#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <string>

namespace {
void require(bool condition, const std::string& message) {
    if (!condition) throw std::runtime_error(message);
}
}

int main() {
    try {
        biosec::BioSecDhcpEngine engine;
        const auto results = engine.runAllScenarios();
        require(results.size() == 7, "runAllScenarios must return seven results");
        for (const auto& result : results) {
            require(result.passed, "scenario failed: " + result.name + " — " + result.outcome);
        }

        engine.reset();
        const std::string client = "02:00:00:00:00:03";
        engine.simulate(biosec::MsgType::Discover, client);
        const auto first = engine.snapshot();
        require(first.availableAddresses == 9, "DISCOVER should reserve one address");
        engine.simulate(biosec::MsgType::Discover, client);
        require(engine.snapshot().availableAddresses == 9,
                "repeated DISCOVER should reuse the client's offered address");
        const auto lease = first.leases.back().ip;
        engine.simulate(biosec::MsgType::Release, client);
        engine.simulate(biosec::MsgType::Discover, client);
        const auto afterReuse = engine.snapshot();
        require(afterReuse.availableAddresses == 9, "released address should be reusable");
        require(afterReuse.leases.back().ip == lease, "pool should reuse the released address");
        engine.simulate(biosec::MsgType::Request, client, client, "192.168.10.250");
        require(engine.snapshot().packetLog.back().find("NAK") != std::string::npos,
                "REQUEST for an address not leased to this client must receive NAK");

        engine.runScenario("DHCP starvation burst");
        const std::string attacker = "02:AA:BB:CC:DD:01";
        const auto beforeQuarantine = engine.snapshot();
        require(beforeQuarantine.blocked > 0, "starvation burst should throttle the attacker");
        engine.simulate(biosec::MsgType::Discover, attacker);
        require(engine.snapshot().blocked > beforeQuarantine.blocked, "quarantined client should stay blocked");

        engine.runScenario("Gateway preservation");
        const auto gateway = engine.snapshot();
        require(gateway.blocked == 1, "spoofed gateway identity should be rejected");
        require(gateway.alerts.size() == 1, "gateway spoof should be visible as a critical alert");
        const auto gatewayCell = std::find_if(gateway.devices.begin(), gateway.devices.end(), [](const biosec::DeviceCell& cell) { return cell.label == "Gateway"; });
        require(gatewayCell != gateway.devices.end(), "gateway self-cell must remain registered");

        engine.reset();
        engine.simulate(biosec::MsgType::Discover, "02:AA:BB:CC:DD:01", "02:AA:BB:CC:DD:02");
        const auto spoof = engine.snapshot();
        require(spoof.blocked == 1, "MAC mismatch should be blocked");
        require(!spoof.alerts.empty(), "MAC mismatch should create an alert");

        std::cout << "PASS: 7 built-in scenarios, lease lifecycle, and spoof alert checks\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "FAIL: " << error.what() << '\n';
        return 1;
    }
}
