__int64 __fastcall sub_C40(__int64 a1, __int64 a2, double a3)
{
  __int64 result; // rax
  double v5; // xmm2_8
  __int64 v6; // rdi
  __int64 v7; // rax
  int v8; // eax
  __int64 v9; // rax
  __int64 v10; // rax
  __int64 v11; // rax
  int v12; // eax
  __int64 v13; // rax
  int v14; // eax
  __int64 v15; // rax
  __int64 v16; // rax
  int v17; // ebx
  __int64 v18; // rax
  unsigned __int8 v19; // al
  __int64 v20; // rax
  int v21; // ebx
  __int64 v22; // rax
  unsigned __int8 v23; // al
  __int64 v24; // rax
  __int64 v25; // rax
  __int64 v26; // rax
  __int64 v27; // rax
  __int64 v28; // rcx
  int v29; // edx
  int v30; // r9d
  __int64 v31; // rbx
  __int64 v32; // rax
  __int64 v33; // rax
  __int64 v34; // rax
  char v35; // al
  __int64 v36; // rax
  char v37; // al
  __int64 v38; // rax
  __int64 v39; // rax
  __int64 v40; // rax
  __int64 v41; // rcx
  __int64 i; // rdi
  char v43; // si
  __int64 v44; // rax
  __int64 v45; // rax
  __int64 v46; // rax
  __int64 v47; // rax
  __int64 v48; // rax
  unsigned int v49; // eax
  int v50; // r8d
  int v51; // r9d
  char v52; // bl
  char v53; // cl
  int v54; // ebx
  double v55; // xmm2_8
  char v56[8]; // [rsp+40h] [rbp-30h] BYREF
  char v57[8]; // [rsp+48h] [rbp-28h] BYREF
  _DWORD v58[8]; // [rsp+50h] [rbp-20h] BYREF
  int v59; // [rsp+B0h] [rbp+40h] BYREF
  __int64 v60; // [rsp+B8h] [rbp+48h] BYREF

  sub_4E28(0x4000000000000LL, "%a First notify\n", a3);
  sub_4F40();
  result = (*(__int64 (__fastcall **)(void *, _QWORD, char *))(qword_A2A0 + 320))(&unk_71B0, 0, v56);
  if ( result >= 0 )
  {
    sub_4E28(0x4000000000000LL, "%a Start\n", v5);
    sub_2798(&v60);
    v6 = sub_64F4(v60);
    if ( v6 != 0 )
    {
      do
      {
        v7 = sub_4958();
        v8 = (*(__int64 (__fastcall **)(__int64))(v7 + 24))(298);
        sub_4E28(0x4000000000000LL, "Set SmuFeatureControls 0x%x\n", v8);
        v9 = sub_4958();
        if ( (*(unsigned __int8 (__fastcall **)(__int64))(v9 + 8))(639) == 1
          || (v10 = sub_4958(), (*(unsigned __int8 (__fastcall **)(__int64))(v10 + 48))(658) == 1) )
        {
          v13 = sub_4958();
          v14 = (*(__int64 (__fastcall **)(__int64))(v13 + 24))(298);
          sub_27EC(v6, 3, v14 & 0xFFFDFFFF, 0, 0);
          v15 = sub_4958();
          if ( (*(unsigned __int8 (__fastcall **)(__int64))(v15 + 8))(639) == 1 )
          {
            sub_4E28(0x4000000000000LL, "DcBtc Enable on socket %d\n", *(unsigned __int8 *)(v6 + 10));
            v16 = sub_4958();
            v17 = (*(unsigned __int8 (__fastcall **)(__int64))(v16 + 8))(640);
            v18 = sub_4958();
            v19 = (*(__int64 (__fastcall **)(__int64))(v18 + 8))(641);
            sub_4E28(0x4000000000000LL, "DcBtc VID is %x and margin %x\n", v19, v17);
            v20 = sub_4958();
            v21 = (*(unsigned __int8 (__fastcall **)(__int64))(v20 + 8))(641);
            v22 = sub_4958();
            v23 = (*(__int64 (__fastcall **)(__int64))(v22 + 8))(640);
            sub_27EC(v6, 12, v21 | (v23 << 8), 0, 0);
          }
          v24 = sub_4958();
          if ( (*(unsigned __int8 (__fastcall **)(__int64))(v24 + 48))(707) == 1 )
          {
            sub_4E28(0x4000000000000LL, "SocDcBtc Enable on socket %d\n", *(unsigned __int8 *)(v6 + 10));
            sub_27EC(v6, 56, 0, 0, 0);
          }
          v25 = sub_4958();
          if ( (*(unsigned __int8 (__fastcall **)(__int64))(v25 + 48))(658) == 1 )
          {
            sub_4E28(0x4000000000000LL, "FllBtc Enable on socket %d\n", *(unsigned __int8 *)(v6 + 10));
            sub_27EC(v6, 55, 0, 0, 0);
          }
          v26 = sub_4958();
          if ( (*(unsigned __int8 (__fastcall **)(__int64))(v26 + 48))(656) == 1 )
          {
            sub_4E28(0x4000000000000LL, "FddBtc Enable on socket %d\n", *(unsigned __int8 *)(v6 + 10));
            sub_27EC(v6, 67, 0, 0, 0);
          }
          v27 = sub_4958();
          v12 = (*(__int64 (__fastcall **)(__int64))(v27 + 24))(298) & 0x20000;
        }
        else
        {
          v11 = sub_4958();
          v12 = (*(__int64 (__fastcall **)(__int64))(v11 + 24))(298);
        }
        sub_27EC(v6, 3, v12, 0, 0);
        v28 = v6;
        while ( (*(_DWORD *)v28 & 0x20000000) == 0 )
        {
          v28 += *(unsigned __int16 *)(v28 + 6);
          if ( v28 == 0 || *(_BYTE *)(v28 + 10) != 0xFF && *(_BYTE *)(v6 + 10) != *(_BYTE *)(v28 + 10) )
            goto LABEL_22;
        }
        v28 = 0;
LABEL_22:
        v6 = v28;
      }
      while ( v28 != 0 );
    }
    sub_4E28(0x4000000000000LL, aSetUpCallbackF);
    sub_5010((unsigned int)&unk_7100, v29, (unsigned int)sub_38C8, v30, (__int64)v57);
    (*(void (__fastcall **)(__int64))(qword_A2A0 + 112))(a1);
    v31 = sub_64F4(v60);
    if ( v31 != 0 )
    {
      do
      {
        v32 = sub_4958();
        if ( (*(unsigned int (__fastcall **)(__int64))(v32 + 24))(347) != 0 )
        {
          sub_4E28(0x4000000000000LL, aFmax2);
          sub_320(v58, 0x18u, 0);
          v33 = sub_4958();
          v58[0] = (*(__int64 (__fastcall **)(__int64))(v33 + 24))(347);
          v59 = *(_DWORD *)(v31 + 14);
          sub_4E28(0x2000000, aNbiosmuservice);
          sub_65C0(&v59, 43, v58);
        }
        v34 = sub_4958();
        v35 = (*(__int64 (__fastcall **)(__int64))(v34 + 48))(494);
        sub_4E28(0x4000000000000LL, "Send PcdSyncFloodToApml = %x Status to SMU\n", v35 != 0);
        v36 = sub_4958();
        v37 = (*(__int64 (__fastcall **)(__int64))(v36 + 48))(494);
        sub_27EC(v31, 66, v37 != 0, 0, 0);
        v38 = sub_4958();
        if ( (*(unsigned __int8 (__fastcall **)(__int64))(v38 + 8))(776) == 1 )
        {
          sub_4E28(0x4000000000000LL, aSendEnablehsmp);
          sub_27EC(v31, 65, 0, 0, 0);
        }
        v39 = sub_4958();
        if ( (*(unsigned int (__fastcall **)(__int64))(v39 + 24))(604) != 0 )
        {
          sub_320(v58, 0x18u, 0);
          v40 = sub_4958();
          v58[0] = (*(__int64 (__fastcall **)(__int64))(v40 + 24))(604);
          sub_4E28(0x4000000000000LL, "Send PcdAddiFeatDfPstateIrritator = %x to SMU\n", v58[0]);
          v59 = *(_DWORD *)(v31 + 14);
          sub_4E28(0x2000000, aNbiosmuservice);
          sub_65C0(&v59, 70, v58);
        }
        v41 = v31;
        while ( (*(_DWORD *)v41 & 0x20000000) == 0 )
        {
          v41 += *(unsigned __int16 *)(v41 + 6);
          if ( v41 == 0 || *(_BYTE *)(v41 + 10) != 0xFF && *(_BYTE *)(v31 + 10) != *(_BYTE *)(v41 + 10) )
            goto LABEL_37;
        }
        v41 = 0;
LABEL_37:
        v31 = v41;
      }
      while ( v41 != 0 );
    }
    for ( i = sub_64F4(v60); i != 0; i += *(unsigned __int16 *)(i + 6) )
    {
      v43 = 15;
      v44 = sub_4958();
      if ( (*(unsigned __int16 (__fastcall **)(__int64))(v44 + 16))(408) != 0xFFFF )
      {
        v45 = sub_4958();
        if ( (*(unsigned __int8 (__fastcall **)(__int64))(v45 + 48))(361) != 0 )
        {
          v46 = sub_4958();
          if ( (*(unsigned __int8 (__fastcall **)(__int64))(v46 + 16))(408) >= (unsigned __int8)(*(_DWORD *)(i + 14) >> 20) )
          {
            v47 = sub_4958();
            if ( (*(unsigned __int8 (__fastcall **)(__int64))(v47 + 16))(408) <= *(_BYTE *)(i + 22) )
            {
              v43 = 2;
              sub_4E28(0x100000, aEnhancedPioSet);
            }
          }
        }
      }
      v48 = sub_4958();
      v49 = (*(__int64 (__fastcall **)(__int64))(v48 + 24))(393);
      v50 = *(unsigned __int8 *)(i + 10);
      v51 = *(unsigned __int8 *)(i + 12);
      v52 = (v49 >> (4 * (v51 + 4 * v50))) & 0xF;
      sub_4E28(
        0x100000,
        "-- Socket%d NBIO%d Pcd LclkFreqValue = 0x%x\n",
        v50,
        v51,
        (v49 >> (4 * (v51 + 4 * v50))) & 0xF);
      v53 = v52;
      if ( v52 == 15 )
        v53 = v43;
      if ( v53 == 2 )
      {
        v54 = (*(unsigned __int8 *)(i + 12) << 16) | 0x202;
        sub_4E28(
          0x4000000000000LL,
          "Send BIOSSMC_MSG_SetLclkDpmLevelRange Socket:%d NBIO:%d LclkFreqValue:0x%x\n",
          *(unsigned __int8 *)(i + 10),
          *(unsigned __int8 *)(i + 12),
          2);
        sub_27EC(i, 52, v54, 0, 0);
      }
      if ( (*(_DWORD *)i & 0x20000000) != 0 )
        break;
    }
    sub_3EFC(v60);
    return sub_4E28(0x4000000000000LL, "%a End\n", v55);
  }
  return result;
}
