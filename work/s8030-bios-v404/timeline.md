# Timeline (append-only)

## 2026-11-25T07:16:00.3847663+09:00 | lead | init
- action: case-init
- command_or_ref: skills/scripts/case-init.ps1
- result_summary: case directory created; scope ready_for_act=true
- artifacts: [scope.md, workitems.md]
- evidence_ids: []
- decision_delta: [case_initialized]
- carry_forward_refs: [scope.md]
- next: open PRIMARY SKILL.md and ACT within scope

## 2026-11-25T07:17:00+09:00 | cre | uefi-extract
- action: Extracted top-level UEFI firmware volumes and PE/TE modules
- command_or_ref: notes/uefi_extract.py
- result_summary: 8 firmware volumes, 199 FFS files, 167 direct PE/TE modules
- artifacts: [evidence/uefi_extract/manifest.json, evidence/E-001.md]
- evidence_ids: [E-001]
- decision_delta: [phase=init->static_extraction]
- carry_forward_refs: [scope.md]
- next: decompress GUID-defined LZMA sections

## 2026-11-25T07:18:00+09:00 | cre | uefi-decompress
- action: Decompressed all GUID-defined LZMA sections and indexed nested modules
- command_or_ref: notes/uefi_decompress.py; notes/index_modules.py
- result_summary: 11/11 sections decompressed, 2 nested volumes, 587 nested modules, 754 total modules
- artifacts: [evidence/E-002.md]
- evidence_ids: [E-002]
- decision_delta: [nested_module_coverage=complete]
- carry_forward_refs: [scope.md, evidence/E-001.md]
- next: identify PSP/SMU and Milan memory-control modules

## 2026-11-25T07:26:00+09:00 | cre | psp-smu-extract
- action: Parsed the ROM PSP directory and extracted embedded firmware payloads
- command_or_ref: notes/extract_psp.py
- result_summary: PSP directory at 0x176000; SMU candidate at 0x176900 size 0x15540
- artifacts: [evidence/psp/psp_manifest.json, evidence/E-003.md]
- evidence_ids: [E-003]
- decision_delta: [runtime_policy_owner=smu_firmware]
- carry_forward_refs: [scope.md, evidence/E-002.md]
- next: recover editable DF PState controls from CBS HII

## 2026-11-25T07:28:00+09:00 | cre | cbs-ifr
- action: Parsed CbsSetupDxeGN HII/IFR and located DF PState controls
- command_or_ref: notes/hii_ifr.py; notes/ifr_questions.py
- result_summary: DF PState Mode Select question 328; DF PState FClk Limit question 329
- artifacts: [evidence/E-004.md]
- evidence_ids: [E-004]
- decision_delta: [df_pstate_experiment_available=true]
- carry_forward_refs: [scope.md, evidence/E-001.md]
- next: inspect SMU feature mask and APCB overrides

## 2026-11-25T07:30:00+09:00 | cre | smu-feature-control
- action: Decompiled SMU feature initialization and platform fixup paths
- command_or_ref: notes/ida_survey.py; IDA sub_129C, sub_296C, sub_6BAC
- result_summary: feature mask 0x06DAFFFF enables FCLK DPM and DF CStates; APCB can override related bits
- artifacts: [evidence/E-006.md, evidence/E-007.md]
- evidence_ids: [E-006, E-007]
- decision_delta: [dominant_hypothesis=df_fclk_or_umc_pstate]
- carry_forward_refs: [scope.md, evidence/E-004.md, evidence/E-003.md]
- next: identify DIMM thermal throttling fields and APCB groups

## 2026-11-25T07:32:00+09:00 | cre | dimm-apcb-controls
- action: Parsed AMD memory configuration status fields and APCB v3 groups
- command_or_ref: notes/parse_hii_strings.py; notes/extract_apcb.py
- result_summary: ODTS command throttle, memory bus frequency limit, refresh controls, and MEMG/PSPG groups located
- artifacts: [evidence/E-005.md, evidence/E-008.md]
- evidence_ids: [E-005, E-008]
- decision_delta: [alternative_hypothesis=umc_odts_or_hidden_tsod]
- carry_forward_refs: [scope.md, evidence/E-006.md]
- next: correlate firmware mechanisms with three measured bandwidth drops

## 2026-11-25T07:33:00+09:00 | cre | thermal-correlation
- action: Correlated cold-start, hot-restart, and no-restart bandwidth transitions with CPU, BMC, and JC42 telemetry
- command_or_ref: notes/analyze_thermal_correlation.py
- result_summary: repeatable 23 GB/s to about 7 GB/s step; CPU frequency remains stable; no-restart drop precedes JC42 max alarm
- artifacts: [evidence/thermal_correlation_summary.json, evidence/telemetry/poweron_vs_hotrestart_synced_1s.csv, evidence/telemetry/ram_jc42_100ms.csv, evidence/E-009.md, evidence/E-010.md, evidence/E-011.md]
- evidence_ids: [E-009, E-010, E-011]
- decision_delta: [cclk_thermal_throttle=excluded, jc42_66c_direct_trigger=excluded]
- carry_forward_refs: [scope.md, evidence/E-004.md, evidence/E-005.md, evidence/E-006.md, evidence/E-007.md]
- next: review evidence graph and finalize reproducible report

## 2026-11-25T07:41:00+09:00 | doc | case-review
- action: Started strict evidence-graph review and corrected work-item, timeline, artifact-path, and heading contracts
- command_or_ref: skills/case-review/scripts/review_case.py
- result_summary: review in progress; runtime values for DF PState and ODTS remain unverified
- artifacts: [scope.md, workitems.md, evidence/E-001.md, evidence/E-009.md]
- evidence_ids: [E-001, E-002, E-003, E-004, E-005, E-006, E-007, E-008, E-009, E-010, E-011]
- decision_delta: [handoff_status=review_in_progress]
- carry_forward_refs: [scope.md, report/2026-11-25_firmware-S8030GM2NE-memory-bandwidth-report.md]
- next: verify artifact hashes and fix all strict-review findings

## 2026-11-25T07:47:00+09:00 | doc | handoff
- action: Completed formal report, evidence index, diagram source, anonymized field journal, leak scan, and strict case review
- command_or_ref: docs-generator; diagram-generator; field-journal; review_case.py --verify-hashes --strict
- result_summary: 11 evidence records, 6 findings, 2 paths; strict review PASS with 0 errors and 0 warnings
- artifacts: [report/2026-11-25_firmware-S8030GM2NE-memory-bandwidth-report.md, report/case-review.md, report/memory_bandwidth_control_flow.mmd]
- evidence_ids: [E-001, E-002, E-003, E-004, E-005, E-006, E-007, E-008, E-009, E-010, E-011]
- decision_delta: [handoff_status=passed, root_cause=not_closed_single_threshold]
- carry_forward_refs: [scope.md, workitems.md, report/FINDINGS.md, report/PATHS.md]
- next: run DF PState Limit Highest and FClk 1600 MHz controlled comparison; capture FCLK/UCLK/MCLK and ODTS telemetry

## 2026-11-25T09:20:10+08:00 | cre | runtime-clock-invariance
- action: Temporarily exposed HSMP and sampled FCLK, MCLK, PROCHOT, CCLK limit, power, and DDR utilisation during the RAM collapse
- command_or_ref: hsmp_probe.c; analyze_hsmp_clock_test.py
- result_summary: Bandwidth fell 23.504 -> 6.934 GB/s while FCLK/MCLK stayed 1200/1200 MHz, PROCHOT stayed 0, and CCLK limit stayed 3450 MHz
- artifacts: [evidence/E-012.md, evidence/runtime_hsmp_20261125/hsmp_clock_test_analysis_20261125.json]
- evidence_ids: [E-012]
- decision_delta: [df_fclk_pstate=excluded, mclk_frequency_switch=excluded, cpu_prochot=excluded]
- carry_forward_refs: [scope.md, evidence/E-005.md, evidence/E-009.md]
- next: verify whether all populated channels collapse together when the working set spans all UMCs

## 2026-11-25T09:31:53+08:00 | cre | span-channel-collapse
- action: Ran a 72 GiB three-array benchmark with per-channel DF counts, HSMP clocks, and BMC DIMM temperatures
- command_or_ref: run_span_hsmp_df_test.sh; analyze_span_test.py
- result_summary: All four populated channels loaded; bandwidth fell 24.562 -> 8.712 GB/s at A0/B0 68/66 C while E0/F0 were 55/55 C and clocks stayed 1200/1200 MHz
- artifacts: [evidence/E-013.md, evidence/runtime_hsmp_20261125/span_test_analysis_20261125.json]
- evidence_ids: [E-013]
- decision_delta: [trigger_pair=A0_B0, throttle_scope=all_populated_channels, clocks=invariant]
- carry_forward_refs: [scope.md, evidence/E-012.md]
- next: restore HSMP Auto, verify standalone GPU output remains selected, and finalize the revised root-cause statement

## 2026-11-25T09:45:23+08:00 | lead | configuration-restored
- action: Restored HSMP support to Auto, rebooted, verified BIOS attributes and SSH availability
- command_or_ref: Redfish Bios/Bios.SD; wait_ssh.py; probe_bmc_state.py
- result_summary: HSMP=Auto, DF CStates=Auto, NPS4 retained, onboard ASPEED VGA enabled, active video External; Linux reachable
- artifacts: [evidence/E-014.md, evidence/runtime_hsmp_20261125/bmc_state_final_20261125.json]
- evidence_ids: [E-014]
- decision_delta: [diagnostic_configuration=restored, display_output=discrete_gpu]
- carry_forward_refs: [scope.md, evidence/E-012.md, evidence/E-013.md]
- next: finalize report and handoff

## 2026-11-25T10:31:27+08:00 | cre | d0-tolerant-four-channel
- action: Compared NPS4, NPS1, 256-byte interleave, and NPS2 while keeping damaged D0 unused; tested 2/4/8/12-thread cross-node placement at full fan speed
- command_or_ref: analyze_nps2_thread_scaling.py; amd_df counters; BMC DIMM sampling
- result_summary: NPS2 exposes two 64 GB nodes and raises four-channel aggregate bandwidth to 40.7-48.1 GB/s; all thread counts still thermally drop when A0/B0 reach 67-68 C
- artifacts: [evidence/E-015.md, evidence/E-016.md, evidence/runtime_nps2_20261125/nps2_thread_scaling_summary_20261125.json]
- evidence_ids: [E-015, E-016]
- decision_delta: [bandwidth_limit_setting=NPS2, remaining_limit=A0_B0_airflow]
- carry_forward_refs: [scope.md, evidence/E-013.md]
- next: retain best configuration and document cooling remediation

## 2026-11-25T10:33:13+08:00 | lead | best-configuration
- action: Verified NPS2, Auto interleave, Full Speed fan, external video, and two-node Linux topology with no benchmark left running
- command_or_ref: Redfish BIOS readback; numactl --hardware; process audit
- result_summary: Best validated D0-tolerant configuration retained
- artifacts: [evidence/E-017.md, evidence/runtime_nps2_20261125/bmc_state_final_nps2_fullfan_20261125.json]
- evidence_ids: [E-017]
- decision_delta: [configuration=NPS2_fullfan_external_video]
- carry_forward_refs: [scope.md, evidence/E-015.md, evidence/E-016.md]
- next: improve A0/B0 DIMM airflow and repeat the 2-12 thread scaling test
