__int64 __fastcall sub_22B4(__int64 a1, __int64 a2, double a3)
{
  double v4; // xmm2_8
  char v6[40]; // [rsp+20h] [rbp-28h] BYREF
  int v7; // [rsp+50h] [rbp+8h] BYREF

  sub_4E28(0x4000000000000LL, "%a Start\n", a3);
  sub_300(v6, 0x18u);
  *(_QWORD *)v6 = a1;
  v7 = *(_DWORD *)(qword_A280 + 14);
  sub_4E28(0x2000000, aNbiosmuservice);
  sub_65C0(&v7, 22, v6);
  sub_4E28(0x4000000000000LL, "%a Exit\n", v4);
  return 0;
}
