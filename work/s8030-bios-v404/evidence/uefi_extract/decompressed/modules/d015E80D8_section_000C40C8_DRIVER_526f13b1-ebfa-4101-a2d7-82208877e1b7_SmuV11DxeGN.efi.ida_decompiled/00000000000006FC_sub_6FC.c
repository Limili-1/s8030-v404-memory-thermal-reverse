__int64 __fastcall sub_6FC(__int64 a1, __int64 a2)
{
  double v2; // xmm2_8
  unsigned int v3; // r14d
  __int64 v4; // rdi
  __int64 v5; // rsi
  __int64 v6; // rbx
  __int64 v8; // rax
  unsigned int v9; // ebx
  __int64 v10; // rax
  __int64 v11; // rax
  __int64 v12; // rax
  __int64 v13; // rcx
  __int64 v14; // rax
  unsigned int v15; // eax
  __int64 v16; // rsi
  __int64 v17; // r9
  __int64 v18; // r8
  __int64 v19; // rax
  unsigned __int16 v20; // ax
  unsigned int v21; // edi
  int v22; // eax
  unsigned int v23; // edi
  int v24; // ebx
  double v25; // xmm2_8
  __int64 v26; // rax
  int v27; // eax
  int v28; // edi
  __int64 v29; // rbx
  unsigned int v30; // edi
  double v31; // xmm2_8
  double v32; // xmm2_8
  double v33; // xmm2_8
  __int64 v34; // rcx
  int v35; // edx
  int v36; // r9d
  __int64 v37; // [rsp+40h] [rbp-20h] BYREF
  __int64 v38; // [rsp+48h] [rbp-18h] BYREF
  _BYTE v39[8]; // [rsp+50h] [rbp-10h] BYREF
  _BYTE v40[8]; // [rsp+58h] [rbp-8h] BYREF
  __int64 v41; // [rsp+90h] [rbp+30h] BYREF
  __int64 v42; // [rsp+98h] [rbp+38h] BYREF
  __int64 v43; // [rsp+A0h] [rbp+40h] BYREF
  char *v44; // [rsp+A8h] [rbp+48h] BYREF

  v42 = a2;
  v41 = a1;
  sub_486C(43286);
  sub_4E28(0x4000000000000LL, "%a\n", v2);
  LODWORD(v42) = 0;
  v37 = 0;
  v43 = 0xFFFFFFFFLL;
  v3 = sub_4F40();
  sub_4E28(0x4000000000000LL, "PackageType = %d\n", v3);
  (*(void (__fastcall **)(__int64 *, void *, _QWORD, void *))(qword_A2A0 + 128))(&v37, &unk_7210, 0, &unk_72B0);
  (*(void (__fastcall **)(__int64 *, void *, _QWORD, __int64 (__fastcall **)(int, int, int, int, __int64, __int64, __int64)))(qword_A2A0 + 128))(
    &v37,
    &unk_7110,
    0,
    off_7348);
  (*(void (__fastcall **)(__int64 *, void *, _QWORD, void *))(qword_A2A0 + 128))(&v37, &unk_71C0, 0, &unk_7300);
  sub_2798(&v38);
  v4 = v38;
  v5 = sub_64F4(v38);
  v6 = (*(__int64 (__fastcall **)(__int64, __int64, __int64 *))(qword_A2A0 + 64))(6, 772, &v41);
  if ( v6 < 0 )
  {
    sub_4E28(0x4000000000000LL, aAAllocationFai, aSmuv11dxeentry);
    return v6;
  }
  if ( v3 == 4 )
  {
    v8 = sub_4958();
    if ( (*(unsigned __int8 (__fastcall **)(__int64))(v8 + 8))(638) == 1 )
    {
      sub_4D00((unsigned __int8)(*(_DWORD *)(v5 + 14) >> 20), 381636, &v42);
      if ( (unsigned int)(v42 - 1) <= 0xFFFFFFFD )
      {
        v9 = 25 * (unsigned __int8)((unsigned int)v42 >> 17);
        v10 = sub_4958();
        if ( (*(unsigned int (__fastcall **)(__int64))(v10 + 24))(779) <= 0xC8 )
        {
          v11 = sub_4958();
          v9 += (*(__int64 (__fastcall **)(__int64))(v11 + 24))(779);
        }
        sub_4E28(0x4000000000000LL, "CPU Fmax= %d\n", v9);
        sub_4994(779, v9);
      }
    }
  }
  sub_35F4(v3, v41);
  sub_1564(v3);
  v12 = sub_64F4(v4);
  sub_6884(v13, v12, v41);
  v14 = sub_4958();
  v15 = (*(__int64 (__fastcall **)(__int64))(v14 + 24))(298);
  sub_296C(v15);
  sub_2C5C(v41);
  v16 = sub_64F4(v4);
  if ( v16 != 0 )
  {
    while ( 1 )
    {
      sub_4E28(0x100000, aSmuVersionEnd);
      sub_27EC(v16, 5, v41, HIDWORD(v41), 0);
      LOBYTE(v17) = 16;
      LOBYTE(v18) = 1;
      sub_4BE8(v41, 772, v18, v17);
      sub_27EC(v16, 16, 772, 0, 0);
      v6 = (*(__int64 (__fastcall **)(__int64, __int64, _BYTE *))(qword_A2A0 + 64))(6, 128, v39);
      if ( v6 < 0 )
        break;
      v43 = 0xFFFFFFFFLL;
      v19 = sub_4958();
      v20 = (*(__int64 (__fastcall **)(__int64))(v19 + 16))(630);
      v21 = v20;
      if ( v20 == 0 )
        v21 = 4;
      v22 = (*(__int64 (__fastcall **)(__int64, _QWORD, _QWORD, __int64 *))(qword_A2A0 + 40))(1, 0, v21, &v43);
      v23 = v21 << 12;
      v24 = v22;
      sub_4E28(0x4000000000000LL, "AgmLogDram Address = 0x%x, size = 0x%x\n", v43, v23);
      sub_4E28(0x4000000000000LL, "Status = 0x%x\n", v24);
      if ( v23 != 0 )
        sub_300((char *)v43, v23);
      sub_27EC(v16, 6, v43, HIDWORD(v43), 0);
      if ( *(_BYTE *)(v16 + 24) == 0 )
      {
        v26 = sub_4958();
        v27 = (*(__int64 (__fastcall **)(__int64))(v26 + 24))(706);
        v28 = v27;
        if ( v27 != 0 )
        {
          sub_4E28(0x4000000000000LL, "Allocating DramBufferSize = 0x%x\n", v27);
          v29 = (*(__int64 (__fastcall **)(_QWORD, __int64, _QWORD, char **))(qword_A2A0 + 40))(
                  0,
                  10,
                  (unsigned int)(v28 << 8),
                  &v44);
          sub_4E28(0x4000000000000LL, "Status = 0x%x\n", v29);
          if ( v29 >= 0 )
          {
            sub_4E28(0x4000000000000LL, "SmuDramBufferAddress = 0x%x\n", (_DWORD)v44);
            v30 = v28 << 20;
            if ( v30 != 0 )
              sub_300(v44, v30);
            sub_27EC(v16, 7, (_DWORD)v44, HIDWORD(v44), v30);
          }
        }
        else
        {
          sub_4E28(0x4000000000000LL, aAllocationFail);
        }
      }
      sub_4E28(0x4000000000000LL, "%a Start\n", v25);
      sub_4E28(0x4000000000000LL, "PackageType = %d\n", v3);
      if ( v3 == 16 )
      {
        sub_163C(v16);
      }
      else
      {
        sub_4E28(0x4000000000000LL, "%a Start\n", v31);
        sub_4E28(0x4000000000000LL, "%a End\n", v33);
      }
      sub_4E28(0x4000000000000LL, "%a End\n", v32);
      v34 = v16;
      while ( (*(_DWORD *)v34 & 0x20000000) == 0 )
      {
        v34 += *(unsigned __int16 *)(v34 + 6);
        if ( v34 == 0 || *(_BYTE *)(v34 + 10) != 0xFF && *(_BYTE *)(v16 + 10) != *(_BYTE *)(v34 + 10) )
          goto LABEL_33;
      }
      v34 = 0;
LABEL_33:
      v16 = v34;
      if ( v34 == 0 )
        goto LABEL_34;
    }
    sub_4E28(0x4000000000000LL, aAAllocationFai_0, aSmuv11dxeentry);
    return v6;
  }
LABEL_34:
  sub_206C();
  sub_5010((unsigned int)&unk_71B0, v35, (unsigned int)sub_C40, v36, (__int64)v40);
  sub_486C(43287);
  return 0;
}
