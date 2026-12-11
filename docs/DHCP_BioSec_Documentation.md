# DHCP BioSec Documentation

## Introduction

BioSec-LAN is an offline simulation of a DHCP service protected by a bio-inspired defense pipeline. A DHCP client and server exchange DISCOVER, OFFER, REQUEST, and ACK messages to obtain a LAN address. RELEASE returns a lease; NAK represents a refused request. The project maps immune-system ideas to this protocol: trusted hosts form the self-cell registry, DHCP transactions act as antigens, rate anomalies trigger cytokine throttling, and suspicious traffic receives an anomaly score for quarantine decisions.

## Importance

DHCP is commonly used to configure hosts automatically on local networks. A service under attack can be overwhelmed by large numbers of requests or misled by forged client identity. This project makes those risks observable in a repeatable classroom setting. It also demonstrates protocol state, address-pool pressure, trust registries, replay checks, and defensive response without requiring a live network.

## Objective

Build a reproducible DHCP-only simulation in C++17 that demonstrates normal address allocation and defenses against DHCP starvation, identity spoofing, and repeated transactions. Keep protocol and defense logic independent from the Qt interface so the core can be reviewed or reused without GUI dependencies.

## Advantages

- Runs offline and deterministically without raw sockets or packet-capture privileges.
- Keeps the core engine independent of Qt and external libraries.
- Makes DHCP events, pool pressure, trust decisions, and blocked requests visible.
- Includes seven repeatable scenarios for demonstrations and coursework.
- Separates packet DTOs, memory, rate defense, learning, orchestration, and presentation.

## Disadvantages and Limitations

- The simulator does not encode or parse real DHCP wire packets and cannot interoperate with a DHCP server.
- The adaptive learner is intentionally small and heuristic; it is not a trained classifier.
- The self-cell MAC registry is static within a run and does not provide cryptographic identity.
- The synthetic clock and fixed pool do not model every DHCP timer, relay, option, subnet, or lease-renewal behavior.
- Simulation outcomes illustrate concepts and must not be interpreted as measured production security effectiveness.

## Scope

Only DHCP messages and DHCP address lease behavior are modeled. The code creates no Ethernet frames, opens no sockets, sends no packets, and captures no live traffic. All client identities and addresses are synthetic.
