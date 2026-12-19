# Findings

### F-001
- title: Boot-time memory configuration is split across APCB, ABL, UMC, PMU, and APOB
- severity: n/a_re
- category: reverse_algo
- status: validated
- evidence_ids: [E-001, E-002, E-008]
- location: APCB v0x30, AmdMemSspSp3Pei, AmdMemTestExPei, AmdFabricSspPei
- impact: Training, interleave, PMU state, and BIST results are fixed during boot, not continuously re-evaluated by UEFI.
- confidence: high
- repro_steps: Inspect APCB MEMG/PSPG groups and decompile the AMD PEIM memory modules.
- remediation: n/a for pure RE

### F-002
- title: BIOS enables runtime DF/FCLK dynamic PStates by default on the SP3 path
- severity: n/a_re
- category: design
- status: validated
- evidence_ids: [E-003, E-004, E-006, E-007]
- location: SmuV11DxeGN VA 0x129C, 0x6BAC; CbsSetupDxeGN IFR 0x120F0/0x12135
- impact: SMU may move Fabric PState after Linux boot while CCLK remains high, causing a large memory-access bandwidth step.
- confidence: medium
- repro_steps: Compare feature bit 0x200/0x80000 with CBS DF PState IFR options and run a Limit Highest test.
- remediation: Use DF PState Limit Highest 1600 MHz as a diagnostic experiment, not as a thermal fix.

### F-003
- title: UMC thermal controls found in firmware are capable of large step throttling
- severity: n/a_re
- category: design
- status: candidate
- evidence_ids: [E-005, E-007, E-008]
- location: AmdMemSspSp3Dxe HII string IDs 19/23/26/28/37/38
- impact: ODTS command throttling or Mem Bus Freq Limit could explain a stable low throughput floor; refresh-only controls are unlikely to explain the full ratio.
- confidence: medium
- repro_steps: Read AMD Mem Configuration Status and correlate ODTS/Mem Bus Freq Limit values with the benchmark step.
- remediation: Obtain hidden TSOD/UMC telemetry before changing APCB values.

### F-004
- title: CPU CCLK thermal throttling is inconsistent with the measured transition
- severity: n/a_re
- category: other
- status: validated
- evidence_ids: [E-009, E-010]
- location: cold/hot synchronized sensor and bandwidth series
- impact: CPU average frequency remains about 2.75-2.77 GHz while bandwidth falls by roughly 3.3 times.
- confidence: high
- repro_steps: Compare cold_cpu_freq_avg_mhz and hot_cpu_freq_avg_mhz immediately before and after the bandwidth step.
- remediation: n/a

### F-005
- title: The readable JC42 66 C limit is not the common trigger for all three drops
- severity: n/a_re
- category: design
- status: validated
- evidence_ids: [E-009, E-011]
- location: ram_jc42_events.csv and ram_jc42_100ms.csv
- impact: No-restart bandwidth collapses at 18.657 s when JC42 reads 57.75/57.25 C with no max alarm.
- confidence: high
- repro_steps: Compare event time with nearest JC42 sample and first max-alarm time.
- remediation: Do not equate JC42 temp1_max with the effective DIMM/UMC throttling threshold.

### F-006
- title: The 66-68 C association is stateful and is not a linear temperature curve
- severity: medium
- category: design
- status: validated
- evidence_ids: [E-009, E-010, E-011]
- location: three bandwidth state transitions
- impact: Temperature continues rising after the bandwidth floor is reached, while bandwidth remains flat; hot/no-restart runs drop sooner.
- confidence: high
- repro_steps: Compare onset/full-drop times and post-drop plateaus across the three runs.
- remediation: Use a controlled DF PState experiment and hidden-sensor telemetry to separate trigger source from threshold value.

### F-007
- title: FCLK, MCLK, and PROCHOT remain unchanged across the runtime bandwidth collapse
- severity: high
- category: design
- status: validated
- evidence_ids: [E-012, E-013]
- location: HSMP GET_FCLK_MCLK and GET_PROC_HOT, socket 0
- impact: The 23.5 to 6.9 GB/s and 24.6 to 8.7 GB/s transitions occurred at a constant 1200 MHz FCLK and 1200 MHz MCLK with PROCHOT low, excluding DF/FCLK PState switching, MCLK frequency switching, and CPU PROCHOT as the immediate cause.
- confidence: high
- repro_steps: Temporarily expose HSMP, sample FCLK/MCLK and PROCHOT every 0.5 s during the RAM benchmark, and align the bytes/sec transition with the HSMP series.
- remediation: Treat DF PState locking as non-causal for this reproduction; investigate UMC command throttling and DIMM thermal-status delivery.

### F-008
- title: The hot A0/B0 pair triggers a host-wide memory throughput limit
- severity: high
- category: design
- status: validated
- evidence_ids: [E-013]
- location: 72 GiB span test across DF channels 0, 1, 6, and 7
- impact: All four loaded channels carried bulk traffic in the high state. They fell together after A0/B0 reached 68/66 C even though E0/F0 were only 55/55 C, leaving A/B at about 7.40e7 beats/s and E/F at about 0.85e6 beats/s with clocks unchanged.
- confidence: high
- repro_steps: Cool A0/B0 below 57 C, run a 72 GiB three-array kernel, record per-channel DF counts, HSMP clocks, and BMC DIMM temperatures, then compare high, transition, and low states.
- remediation: Focus on the host UMC memory-throttle path, especially ODTS command-throttle behavior and the thermal-status source for the A/B pair.

### F-009
- title: Small-footprint RAM tests have a structural A/B-only traffic bias
- severity: medium
- category: design
- status: validated
- evidence_ids: [E-013]
- location: 6 GiB default benchmark and 72 GiB span comparison
- impact: The default 3 x 2 GiB working set loaded DF channels 0/1 almost exclusively, heating A0/B0 while E0/F0 stayed near inlet temperature. A 72 GiB working set engaged channels 6/7 as well, but A/B still crossed the throttle threshold first.
- confidence: high
- repro_steps: Compare DF channel counts and DIMM temperatures for the default 6 GiB benchmark against the 72 GiB span test.
- remediation: Do not use the default small-footprint heating curve as a whole-system memory thermal qualification; separately measure and validate interleave and address placement.

### F-010
- title: NPS2 plus cross-domain placement unlocks all four healthy memory channels
- severity: high
- category: configuration
- status: validated
- evidence_ids: [E-015, E-017]
- location: CbsDfCmnDramNps, Linux NUMA topology, DF channels 0/1/6/7
- impact: NPS4, NPS1, and NPS1 with 256-byte interleave remained around 23.3-23.5 GB/s with A/B as the dominant channels. NPS2 exposed two 64 GB NUMA nodes and cross-node threads raised aggregate bandwidth to 40.7-48.1 GB/s with all four healthy channels active.
- confidence: high
- repro_steps: Keep D0 unused, set NPS2, boot with two NUMA nodes, run a memory benchmark with working pages distributed across both nodes, and record per-channel DF counts.
- remediation: Use NPS2 and cross-node/interleaved allocation for maximum four-channel aggregate bandwidth on the current A0/B0/E0/F0 population.

### F-011
- title: The remaining four-channel limit is A0/B0 DIMM airflow, not CPU or DF throttling
- severity: high
- category: thermal
- status: validated
- evidence_ids: [E-016, E-017]
- location: A0/B0 DIMM sensors; HWHLT5001 Full Speed
- impact: With Full Speed selected and SYS_FAN_1 around 1794-1932 RPM, 2/4/8/12-thread runs all dropped as A0/B0 reached 67-68/64-65 C while CPU Tctl was only 58-59 C. Lower thread counts delayed but did not prevent the collapse.
- confidence: high
- repro_steps: Run NPS2 cross-node bandwidth tests at 2, 4, 8, and 12 threads with full fan and correlate the first low-bandwidth sample with each DIMM temperature.
- remediation: Add high-static-pressure DIMM airflow, connect the missing chassis fans, lower MB inlet below roughly 38 C if possible, and target A0/B0 below 64 C under sustained four-channel load.

### F-012
- title: Current A0/B0/E0/F0 population is a valid four-healthy-channel fallback when D0 is ignored
- severity: medium
- category: configuration
- status: validated
- evidence_ids: [E-015, E-017]
- location: BMC memory inventory and DF channel activity
- impact: The board manual recommends C0/D0/G0/H0 for four-DIMM maximum performance, but that plan is not usable with a damaged D0 channel. Tests confirm that A0/B0/E0/F0 can still drive four active UMCs under NPS2.
- confidence: high
- repro_steps: Keep D0 absent, populate A0/B0/E0/F0, set NPS2, and verify nonzero DF traffic on channels 0/1/6/7.
- remediation: Do not move DIMMs into the damaged D0 slot; optimize cooling for the existing four healthy channels.
