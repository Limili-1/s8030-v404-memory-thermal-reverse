__int64 __fastcall sub_38C8(__int64 a1, __int64 a2, double a3)
{
  int v4; // eax
  double v5; // xmm2_8
  __int64 v7; // [rsp+40h] [rbp+18h] BYREF

  sub_4E28(0x4000000000000LL, "%a Start\n", a3);
  v7 = 0;
  v4 = (*(__int64 (__fastcall **)(__int64 *, void *, _QWORD, void *))(qword_A2A0 + 128))(&v7, &unk_7260, 0, &unk_A290);
  sub_4E28(0x4000000000000LL, "Publish DXE_AMD_NBIO_SMU_INIT_COMPLETE_PROTOCOL(0x%x)\n", v4);
  (*(void (__fastcall **)(__int64))(qword_A2A0 + 112))(a1);
  return sub_4E28(0x4000000000000LL, "%a End\n", v5);
}
