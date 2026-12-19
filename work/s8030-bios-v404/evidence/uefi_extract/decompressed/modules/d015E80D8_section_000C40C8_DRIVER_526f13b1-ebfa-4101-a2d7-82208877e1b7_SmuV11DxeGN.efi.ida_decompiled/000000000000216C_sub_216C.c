unsigned __int64 __fastcall sub_216C(__int64 a1, __int64 a2, double a3)
{
  __int64 v5; // rax
  double v6; // xmm2_8
  unsigned int v7; // ecx
  int v8; // eax
  char v10[40]; // [rsp+20h] [rbp-28h] BYREF
  __int64 v11; // [rsp+50h] [rbp+8h] BYREF

  sub_4E28(0x4000000000000LL, "%a Start\n", a3);
  if ( qword_A280 == 0 )
  {
    sub_2798(&v11);
    qword_A280 = sub_64F4(v11);
  }
  if ( a1 == 0 || a2 == 0 )
    return 0x8000000000000002uLL;
  sub_300(v10, 0x18u);
  sub_300((char *)a2, 0x1Cu);
  v5 = sub_4958();
  if ( ((*(__int64 (__fastcall **)(__int64))(v5 + 24))(298) & 0x400000) == 0 )
    return 0x800000000000000EuLL;
  LODWORD(v11) = *(_DWORD *)(qword_A280 + 14);
  sub_4E28(0x2000000, aNbiosmuservice);
  sub_65C0(&v11, 23, v10);
  v7 = *(_DWORD *)v10;
  if ( *(_DWORD *)v10 == 0 )
    return 0x800000000000000EuLL;
  *(_DWORD *)(a2 + 24) = 0;
  *(_DWORD *)(a2 + 16) = 4000;
  *(_DWORD *)(a2 + 20) = 60000;
  *(_BYTE *)a2 = BYTE2(v7) & 1;
  *(_DWORD *)(a2 + 4) = v7 >> 2;
  v8 = qword_A288;
  *(_DWORD *)(a2 + 8) = v7 & 3;
  *(_DWORD *)(a2 + 12) = v8;
  sub_4E28(0x4000000000000LL, "%a Exit\n", v6);
  return 0;
}
