# Work Items

| ID | title | role | targets | surface | status | evidence | notes |
|----|-------|------|---------|---------|--------|----------|-------|
| WI-001 | Establish scope and auth | lead | case | process | done | | Offline owner-operated ROM |
| WI-002 | Extract and decompress UEFI firmware volumes | cre | 8030V404.ROM | firmware | done | E-001, E-002 | 8 top-level volumes; 754 indexed modules |
| WI-003 | Extract PSP directory and SMU payload | cre | 8030V404.ROM | firmware | done | E-003 | SMU payload fixed in E-003 |
| WI-004 | Recover CBS DF PState HII/IFR controls | cre | CbsSetupDxeGN | HII/IFR | done | E-004 | Question IDs 328 and 329 |
| WI-005 | Recover DIMM thermal status fields and APCB groups | cre | AmdMemSspSp3Dxe, APCB | HII/APCB | done | E-005, E-008 | ODTS and bus-limit candidates identified |
| WI-006 | Decompile SMU feature control and APCB overrides | cre | SmuV11DxeGN | firmware | done | E-006, E-007 | FCLK DPM and DF CStates enabled by mask |
| WI-007 | Correlate three temperature and bandwidth runs | cre | cold, hot, no-restart series | telemetry | done | E-009, E-010, E-011 | Discrete low-bandwidth plateau confirmed |
| WI-008 | Review case graph, report, and field journal | doc | case package | documentation | done | | Strict review PASS; field journal leak scan clean |
| WI-009 | Separate clock/PState from UMC command throttling | cre | HSMP, amd_df, BMC, 72 GiB span | runtime | done | E-012, E-013 | FCLK/MCLK constant; A/B heat triggers four-channel collapse |
| WI-010 | Obtain stable four-channel bandwidth with D0 ignored | cre | NPS modes, DF counts, BMC DIMM temperatures | runtime | done | E-015, E-016, E-017 | NPS2 unlocks four channels; A/B airflow remains limiting |

## Coverage
- [x] Recon/analysis complete for in_scope assets
- [x] Critical/High candidates triaged (or N/A for pure RE)
- [x] Validated findings have Evidence (E-*)
- [x] Path documented (attack/call/solve)
- [x] Timeline continuous across major phases
- [x] Report via docs-generator
- [x] field-journal anonymized

## Refs
- skills/ops/timeline-workitem.md
- skills/ops/evidence-finding-path.md
