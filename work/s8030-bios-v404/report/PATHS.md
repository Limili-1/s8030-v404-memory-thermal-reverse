# Paths

### P-001
- title: Boot-time memory training and status path
- path_type: callflow
- start: APCB MEMG/PSPG configuration
- goal: Initialize UMC/PMU/DF topology and publish memory status
- steps:
  1. APCB v0x30 contains PSPG and MEMG groups — evidence: E-008 — finding: F-001
  2. AMD PEIMs train memory and build APOB/HOB data — evidence: E-001, E-002 — finding: F-001
  3. AmdMemSspSp3Dxe maps status fields into HII — evidence: E-005 — finding: F-003
- residual_risks: APCB token values were not fully name-mapped.

### P-002
- title: Runtime fabric and memory thermal throttling path
- path_type: callflow
- start: BIOS SMU feature-control initialization
- goal: Determine whether SMU/DF/UMC enters a low-bandwidth runtime state
- steps:
  1. SmuV11DxeGN enables FCLK_DPM and DF_CSTATES — evidence: E-006 — finding: F-002
  2. APCB tokens may override DF/DLWM/EDC/LCLK settings — evidence: E-007 — finding: F-002
  3. CBS exposes DF PState and FCLK limit controls — evidence: E-004 — finding: F-002
  4. Measured bandwidth enters a repeatable low plateau with CPU frequency unchanged — evidence: E-009 — finding: F-004
  5. JC42 is below its max threshold at one drop — evidence: E-009 — finding: F-005
  6. HSMP keeps FCLK/MCLK at 1200 MHz and PROCHOT low through the collapse — evidence: E-012 — finding: F-007
  7. A 72 GiB test loads all four populated channels; A/B heat still collapses all four together — evidence: E-013 — finding: F-008, F-009
- residual_risks: The exact ODTS command-throttle or UMC bus-limit register value remains unreadable through HSMP protocol v2.

### P-003
- title: D0-tolerant four-channel bandwidth path
- path_type: solve
- start: A0/B0/E0/F0 healthy DIMM population with D0 absent
- goal: Obtain maximum aggregate bandwidth without using the damaged D0 channel
- steps:
  1. Keep D0 absent and use only A/B/E/F — evidence: E-015, E-017 — finding: F-012
  2. Change NPS4 to NPS2 so Linux exposes two 64 GB memory domains — evidence: E-015 — finding: F-010
  3. Distribute the workload across both NUMA nodes — evidence: E-015 — finding: F-010
  4. Verify all four DF channels carry bulk traffic — evidence: E-015 — finding: F-010
  5. Increase DIMM airflow because A0/B0 still trigger throttling at 67-68 C — evidence: E-016 — finding: F-011
- residual_risks: Full 4-channel bandwidth is not sustainable until A0/B0 cooling improves by roughly 5-8 C.
