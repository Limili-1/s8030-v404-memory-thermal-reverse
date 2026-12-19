__int64 __fastcall sub_2C5C(__int64 a1)
{
  unsigned __int64 v2; // rdi
  unsigned __int16 *v3; // rsi
  __int64 v4; // r9
  __int64 v5; // r8

  sub_4E28(0x4000000000000LL, aSmuBiosInterfa);
  sub_4E28(0x4000000000000LL, aDefaultInfrast);
  sub_4E28(0x4000000000000LL, "  TDP = 0x%x\n", *(_DWORD *)a1);
  sub_4E28(0x4000000000000LL, "  PPT = 0x%x\n", *(_DWORD *)(a1 + 4));
  sub_4E28(0x4000000000000LL, "  TDC = 0x%x\n", *(_DWORD *)(a1 + 8));
  sub_4E28(0x4000000000000LL, "  EDC = 0x%x\n", *(_DWORD *)(a1 + 12));
  sub_4E28(0x4000000000000LL, "  TjMax = 0x%x\n", *(_DWORD *)(a1 + 16));
  sub_4E28(0x4000000000000LL, aPlatformInfras);
  sub_4E28(0x4000000000000LL, "  TDP_PlatformLimit = 0x%x\n", *(_DWORD *)(a1 + 20));
  sub_4E28(0x4000000000000LL, "  PPT_PlatformLimit = 0x%x\n", *(_DWORD *)(a1 + 24));
  sub_4E28(0x4000000000000LL, "  TDC_PlatformLimit = 0x%x\n", *(_DWORD *)(a1 + 28));
  sub_4E28(0x4000000000000LL, "  EDC_PlatformLimit = 0x%x\n", *(_DWORD *)(a1 + 32));
  sub_4E28(0x4000000000000LL, aCbsDebugOption);
  sub_4E28(0x4000000000000LL, "  CoreDldoPsmMargin       = 0x%x\n", *(_DWORD *)(a1 + 48));
  sub_4E28(0x4000000000000LL, "  VddcrCpuVoltageMargin   = 0x%x\n", *(_DWORD *)(a1 + 52));
  sub_4E28(0x4000000000000LL, "  VddcrSocVoltageMargin   = 0x%x\n", *(_DWORD *)(a1 + 56));
  sub_4E28(0x4000000000000LL, "  PcieEsmMode             = 0x%x\n", a1 + 68);
  sub_4E28(0x4000000000000LL, "  DeterminismPercentageEn = 0x%x\n", *(unsigned __int8 *)(a1 + 61));
  sub_4E28(0x4000000000000LL, "  DeterminismPercentage   = 0x%x\n", *(unsigned __int8 *)(a1 + 62));
  sub_4E28(0x4000000000000LL, "  CC1Dis                  = 0x%x\n", *(unsigned __int8 *)(a1 + 60));
  sub_4E28(0x4000000000000LL, "  CCX_VdciAsync           = 0x%x\n", *(unsigned __int8 *)(a1 + 63));
  sub_4E28(0x4000000000000LL, "  DFFO Disable            = 0x%x\n", *(unsigned __int8 *)(a1 + 113));
  sub_4E28(0x4000000000000LL, "  DFLO Disable            = 0x%x\n", *(unsigned __int8 *)(a1 + 114));
  sub_4E28(0x4000000000000LL, aDfCstateConfig);
  sub_4E28(0x4000000000000LL, "  DfCstateConfigOverride  = 0x%x\n", *(unsigned __int8 *)(a1 + 72));
  sub_4E28(0x4000000000000LL, "  DfCstateClkPwrDnEn      = 0x%x\n", *(unsigned __int8 *)(a1 + 73));
  sub_4E28(0x4000000000000LL, "  DfCstateSelfRefrEn      = 0x%x\n", *(unsigned __int8 *)(a1 + 74));
  sub_4E28(0x4000000000000LL, "  DfCstateGmiPwrDnEn      = 0x%x\n", *(unsigned __int8 *)(a1 + 75));
  sub_4E28(0x4000000000000LL, "  DfCstateGopPwrDnEn      = 0x%x\n", *(unsigned __int8 *)(a1 + 76));
  sub_4E28(0x4000000000000LL, aXgmiLink);
  sub_4E28(0x4000000000000LL, "  xGMIForceLinkWidthEn = 0x%x\n", *(unsigned __int8 *)(a1 + 84));
  sub_4E28(0x4000000000000LL, "  xGMIForceLinkWidth   = 0x%x\n", *(unsigned __int8 *)(a1 + 85));
  sub_4E28(0x4000000000000LL, "  xGMIMaxLinkWidthEn   = 0x%x\n", *(unsigned __int8 *)(a1 + 80));
  sub_4E28(0x4000000000000LL, "  xGMIMaxLinkWidth     = 0x%x\n", *(unsigned __int8 *)(a1 + 81));
  sub_4E28(0x4000000000000LL, aTelemetryCalib);
  sub_4E28(0x4000000000000LL, "  Telemetry_VddcrCpu_FullScaleCurrent = %x\n", *(_DWORD *)(a1 + 88));
  sub_4E28(0x4000000000000LL, "  Telemetry_VddcrCpu_Offset = %x\n", *(_DWORD *)(a1 + 92));
  sub_4E28(0x4000000000000LL, "  Telemetry_VddcrSoc_FullScaleCurrent = %x\n", *(_DWORD *)(a1 + 96));
  sub_4E28(0x4000000000000LL, "  Telemetry_VddcrSoc_Offset = %x\n", *(_DWORD *)(a1 + 100));
  sub_4E28(0x100000, "  HTFmaxTemperature = 0x%x\n", *(unsigned __int16 *)(a1 + 116));
  sub_4E28(0x100000, "  HTFmaxFrequency = 0x%x\n", *(unsigned __int16 *)(a1 + 118));
  sub_4E28(0x100000, "  MTFmaxTemperature = 0x%x\n", *(unsigned __int16 *)(a1 + 120));
  sub_4E28(0x100000, "  MTFmaxFrequency = 0x%x\n", *(unsigned __int16 *)(a1 + 122));
  sub_4E28(0x100000, "  CstateBoostThresholdOverride = 0x%x\n", *(unsigned __int16 *)(a1 + 648));
  sub_4E28(0x100000, "  AllCoresFmaxOverride = 0x%x\n", *(unsigned __int16 *)(a1 + 650));
  sub_4E28(0x100000, "  MaxDidDeltaOverride = 0x%x\n", *(unsigned __int8 *)(a1 + 652));
  sub_4E28(0x100000, "  CcaEnabled = 0x%x\n", *(unsigned __int8 *)(a1 + 653));
  sub_4E28(0x100000, "  L3CreditThresholdCeil = 0x%x\n", *(_DWORD *)(a1 + 656));
  sub_4E28(0x4000000000000LL, aCppcApicIds);
  v2 = 0;
  if ( *(_WORD *)(a1 + 128) != 0 )
  {
    v3 = (unsigned __int16 *)(a1 + 132);
    do
      sub_4E28(0x4000000000000LL, "  Logical ID %d -> APIC ID %d\n", v2++, *v3++);
    while ( v2 < *(unsigned __int16 *)(a1 + 128) );
  }
  sub_4E28(0x100000, aSendingThisToT);
  LOBYTE(v4) = 16;
  LOBYTE(v5) = 1;
  sub_4BE8(a1, 772, v5, v4);
  return sub_4E28(0x100000, asc_8F4C);
}
