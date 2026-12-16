# Safety & Security Policy

## Mains AC & Thermal Hardware Safety

This firmware controls high-power AC resistive heating elements (up to 4000 W combined). Software checks alone are **never** a substitute for certified hardware protection:

- Always install an independent **hardware thermal cutoff / bimetallic switch** in series with the heating elements.
- Ensure mains isolation (optocouplers such as `H11AA1` and `MOC3021` / `MOC3052`) meets creepage and clearance requirements before probing live boards.
- Test new modulation or PID changes on a low-voltage resistive dummy load or host simulation (`ctest`) before energizing 230 V AC mains.

## Reporting Vulnerabilities

Please report security or safety-critical issues privately via GitHub Security Advisories rather than posting exploit details in public issues.
