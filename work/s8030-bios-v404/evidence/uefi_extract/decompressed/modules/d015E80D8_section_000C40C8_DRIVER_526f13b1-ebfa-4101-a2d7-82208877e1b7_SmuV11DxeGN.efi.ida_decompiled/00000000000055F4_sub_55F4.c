unsigned __int64 __fastcall sub_55F4(__int64 a1, __int64 a2)
{
  __int64 v2; // rax
  __int64 v3; // rbx
  unsigned __int64 v4; // rax
  __int64 v5; // rcx
  __int64 v6; // rax
  __int64 v8; // rax
  __int64 v9; // rdx
  __int64 v10; // r9
  __int64 v11; // rax
  __int64 v12; // rax
  unsigned __int64 v13; // rdi
  __int64 v14; // rcx
  __int64 v15; // rbx
  __int64 v16; // rax
  __int64 v17; // rax
  __int64 v18; // [rsp+48h] [rbp+10h] BYREF

  v18 = a2;
  v2 = sub_4958();
  v3 = (*(__int64 (__fastcall **)(__int64))(v2 + 32))(620);
  v4 = __readmsr(0xC0010058);
  if ( (v4 & 1) != 0 )
  {
    qword_A2E0 = v4 & 0xFFFFFFFFFFF00000uLL;
    dword_A2C0 = 0x100000 << ((v4 >> 2) & 0xF);
  }
  if ( v3 == 0 )
  {
    sub_4E28(0x4000000000000LL, aAmds3libprivat);
    v6 = sub_6F70(v5, 16);
    v3 = v6;
    if ( v6 == 0 )
    {
      sub_4E28(0x4000000000000LL, aAmds3libprivat_0);
      return 0x8000000000000009uLL;
    }
    *(_WORD *)v6 = 0;
    *(_QWORD *)(v6 + 8) = 0;
    v8 = sub_4958();
    (*(void (__fastcall **)(__int64, __int64))(v8 + 144))(620, v3);
    qword_A2D0 = sub_5010((__int64)&unk_7160, v9, (__int64)sub_5470, v10, (__int64)&v18);
    if ( qword_A2D0 == 0 )
    {
      sub_4E28(0x4000000000000LL, aAmds3savelibCr);
      return 0x8000000000000003uLL;
    }
    if ( (*(__int64 (__fastcall **)(__int64, __int64, char *(__fastcall *)(__int64)))(qword_A2A0 + 368))(
           512,
           8,
           sub_54BC) < 0 )
    {
      sub_4E28(0x4000000000000LL, aAmds3savelibCr_0);
      return 0x8000000000000003uLL;
    }
  }
  qword_A2C8 = v3;
  v11 = sub_4958();
  if ( (*(__int64 (__fastcall **)(__int64))(v11 + 32))(621) == 0 )
  {
    v12 = sub_4958();
    v13 = (*(__int64 (__fastcall **)(__int64))(v12 + 32))(622);
    if ( v13 < 0x4000 )
      v13 = 0x4000;
    sub_4E28(0x4000000000000LL, aAmds3libtableh, v13);
    v15 = sub_6F70(v14, v13 + 4);
    v16 = sub_4958();
    (*(void (__fastcall **)(__int64, __int64))(v16 + 144))(621, v15);
    v17 = qword_A2C8;
    *(_QWORD *)(qword_A2C8 + 8) = v15;
    *(_DWORD *)v15 = 1412649793;
    *(_DWORD *)(v15 + 4) = 1;
    *(_QWORD *)(v15 + 32) = v13;
    *(_QWORD *)(v15 + 40) = 48;
    *(_DWORD *)(v13 + *(_QWORD *)(v17 + 8)) = 22382660;
  }
  return 0;
}
