__int64 __fastcall sub_27EC(__int64 a1, unsigned int a2, int a3, int a4, int a5)
{
  double v5; // xmm2_8
  double v10; // xmm2_8
  _DWORD v12[3]; // [rsp+20h] [rbp-28h] BYREF
  __int64 v13; // [rsp+2Ch] [rbp-1Ch]
  int v14; // [rsp+34h] [rbp-14h]

  sub_4E28(0x4000000000000LL, "%a Start\n", v5);
  sub_320(v12, 0x18u, 0);
  v12[2] = a5;
  v12[0] = a3;
  v13 = 0;
  v14 = 0;
  a5 = *(_DWORD *)(a1 + 14);
  v12[1] = a4;
  sub_4E28(0x2000000, aNbiosmuservice);
  if ( a2 <= 0x49 )
    sub_65C0(&a5, a2, v12);
  else
    sub_4E28(0x100000, aNbiosmuservice_0);
  sub_4E28(0x4000000000000LL, "%a End\n", v10);
  return v12[0];
}
