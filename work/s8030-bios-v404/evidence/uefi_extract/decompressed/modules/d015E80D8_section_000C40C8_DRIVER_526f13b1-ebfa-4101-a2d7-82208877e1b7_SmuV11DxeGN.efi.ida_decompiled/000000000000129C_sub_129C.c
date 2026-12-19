__int64 __fastcall sub_129C(__int64 a1, __int64 a2, double a3)
{
  char *v3; // rdi
  __int64 v4; // rax
  char v5; // al
  char v6; // bl
  char *v7; // r8
  __int64 v8; // rax
  unsigned int v9; // eax
  __int64 v10; // rax
  __int64 v11; // rdx
  __int64 v12; // rax
  __int64 v13; // rdx
  __int64 v14; // rax
  __int64 v15; // rdx
  __int64 v16; // rax
  __int64 v17; // rax
  unsigned int v18; // eax
  __int64 v19; // rax
  __int64 v20; // rax
  __int64 v21; // rax
  int v22; // eax
  __int64 v23; // rax
  unsigned __int8 v24; // al
  unsigned __int8 v25; // bl
  __int64 v26; // rax
  int v27; // eax
  __int64 v28; // rax
  char v29; // al
  double v30; // xmm2_8
  char v31; // bl
  __int64 v32; // rax
  unsigned int v33; // eax
  __int64 v35; // [rsp+40h] [rbp+8h] BYREF
  __int64 v36; // [rsp+48h] [rbp+10h] BYREF

  v35 = a1;
  sub_4E28(0x4000000000000LL, "%a Start\n", a3);
  LODWORD(v35) = 0;
  WORD2(v35) = 0;
  (*(void (__fastcall **)(void *, _QWORD, __int64 *))(qword_A2A0 + 320))(&unk_7180, 0, &v36);
  (*(void (__fastcall **)(__int64, __int64 *))(v36 + 8))(v36, &v35);
  sub_4E28(0x4000000000000LL, "Setting PcdSmuFeatureControlDefines to 0x%x for SP3\n", 115015679);
  sub_4994(298, 115015679);
  v3 = aDisabled;
  if ( (v35 & 0x100000000LL) == 0 )
  {
    sub_4E28(0x4000000000000LL, aEnableB0);
    v4 = sub_4958();
    v5 = (*(__int64 (__fastcall **)(__int64))(v4 + 8))(425);
    v6 = v5;
    if ( v5 != -1 )
    {
      v7 = aDisabled;
      if ( v5 != 0 )
        v7 = aEnabled;
      sub_4E28(0x4000000000000LL, aDlwmSupportA, v7);
      v8 = sub_4958();
      v9 = (*(__int64 (__fastcall **)(__int64))(v8 + 24))(298) & 0xFFFFF7FF;
      if ( v6 != 0 )
        v9 |= 0x800u;
      sub_4994(298, v9);
    }
    v10 = sub_4958();
    LOBYTE(v11) = 116;
    (*(void (__fastcall **)(__int64, __int64))(v10 + 120))(641, v11);
  }
  v12 = sub_4958();
  LOBYTE(v13) = 1;
  (*(void (__fastcall **)(__int64, __int64))(v12 + 160))(658, v13);
  v14 = sub_4958();
  LOBYTE(v15) = 1;
  (*(void (__fastcall **)(__int64, __int64))(v14 + 160))(656, v15);
  v16 = sub_4958();
  if ( (*(unsigned __int8 (__fastcall **)(__int64))(v16 + 8))(85) == 1 )
  {
    sub_4E28(0x4000000000000LL, aCppcOn);
    v17 = sub_4958();
    v18 = (*(__int64 (__fastcall **)(__int64))(v17 + 24))(298) | 0x400000;
  }
  else
  {
    v19 = sub_4958();
    if ( (*(unsigned __int8 (__fastcall **)(__int64))(v19 + 8))(85) != 0 )
      goto LABEL_14;
    sub_4E28(0x4000000000000LL, aCppcOff);
    v20 = sub_4958();
    v18 = (*(__int64 (__fastcall **)(__int64))(v20 + 24))(298) & 0xFFBFFFFF;
  }
  sub_4994(298, v18);
LABEL_14:
  if ( (v35 & 0x100000000LL) != 0 )
  {
    sub_4E28(0x4000000000000LL, aDisablePc6ByDe);
    v21 = sub_4958();
    v22 = (*(__int64 (__fastcall **)(__int64))(v21 + 24))(298);
    sub_4994(298, v22 & 0xFFFBFFFF);
  }
  v23 = sub_4958();
  v24 = (*(__int64 (__fastcall **)(__int64))(v23 + 8))(453);
  v25 = v24;
  if ( v24 != 15 )
  {
    sub_4E28(0x4000000000000LL, "PcdDfCstateEnable = %d\n", v24);
    v26 = sub_4958();
    v27 = (*(__int64 (__fastcall **)(__int64))(v26 + 24))(298);
    sub_4994(298, (v25 != 0 ? 0x80000 : 0) | v27 & 0xFFF7FFFF);
  }
  v28 = sub_4958();
  v29 = (*(__int64 (__fastcall **)(__int64))(v28 + 8))(775);
  v31 = v29;
  if ( v29 != -1 )
  {
    if ( v29 != 0 )
      v3 = aEnabled;
    sub_4E28(0x4000000000000LL, aDiagnosticMode, v3);
    v32 = sub_4958();
    v33 = (*(__int64 (__fastcall **)(__int64))(v32 + 24))(298) & 0xF7FFFFFF;
    if ( v31 != 0 )
      v33 |= 0x8000000u;
    sub_4994(298, v33);
  }
  return sub_4E28(0x4000000000000LL, "%a End\n", v30);
}
