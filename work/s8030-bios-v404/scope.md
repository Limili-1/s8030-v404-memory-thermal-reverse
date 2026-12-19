# Case Scope

## meta
- case_id: s8030-bios-v404
- created: 2026-11-25T07:16:00.3847663+09:00
- operator: local
- project_root: G:\7R13UbuntuSSH
- primary_skill: firmware-pentest/SKILL.md
- primary_id: R8
- lead_role: lead
- specialist_roles: [cre, doc]
- hint: firmware
- preset: offline-sample

## auth
- status: granted
- basis: own_system
- evidence_of_auth: preset:offline-sample (owner-operated local file)
- MUST NOT proceed if status != granted

## in_scope
- assets:
  - G:\7R13UbuntuSSH\s8030_bios_v4.04\8030V404.ROM
- surfaces: [uefi_ffs, psp_smu, apcb, hii_ifr, thermal_logs]
- activities: [static_analysis, decompilation, hash_verification]

## out_of_scope
- assets: []
- activities: [dos, phishing_real_users, unrestricted_exfil]

## network_profile
- mode: offline
- notes: |
    offline | lab_only | authorized_target_only | unrestricted_lab
    Change mode only after auth.status = granted.

## deliverables
- report: true
- field_journal: true
- diagrams: true
- timeline: true

## constraints
- timebox: {}
- stealth: low
- data_handling: anonymize

## signoff
- ready_for_act: true
- checklist:
  - [x] auth.status = granted
  - [x] in_scope.assets non-empty OR offline sample path set
  - [x] network_profile.mode chosen
  - [x] out_of_scope reviewed
  - [x] roles assigned (see skills/ops/role-map.md)

## ops_refs
- skills/ops/scope-contract.md
- skills/ops/evidence-finding-path.md
- skills/ops/role-map.md
- skills/ops/timeline-workitem.md
- skills/ops/IDENTITY.md
