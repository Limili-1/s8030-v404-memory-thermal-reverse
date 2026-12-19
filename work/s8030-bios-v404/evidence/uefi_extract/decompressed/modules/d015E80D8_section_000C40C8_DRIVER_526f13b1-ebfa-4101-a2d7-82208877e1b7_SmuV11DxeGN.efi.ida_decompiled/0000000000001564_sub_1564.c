__int64 __fastcall sub_1564(int a1, __int64 a2, double a3)
{
  __int64 v4; // rdx
  __int64 v5; // rcx
  double v6; // xmm2_8
  double v7; // xmm2_8

  sub_4E28(0x4000000000000LL, "%a Start\n", a3);
  sub_4E28(0x4000000000000LL, "PackageType = %d\n", a1);
  if ( a1 == 16 )
  {
    sub_129C(v5, v4, v6);
  }
  else if ( a1 == 128 )
  {
    sub_4E28(0x4000000000000LL, "%a Start\n", v6);
    sub_4E28(0x4000000000000LL, "Setting PcdSmuFeatureControlDefines to 0x%x for SP3r2\n", 0x20000);
    sub_4994(298, 0x20000);
    sub_4E28(0x4000000000000LL, "%a End\n", v7);
  }
  return sub_4E28(0x4000000000000LL, "%a End\n", v6);
}
