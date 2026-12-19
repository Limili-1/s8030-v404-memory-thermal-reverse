__int64 __fastcall sub_1E10(__int64 a1, unsigned int a2, char *a3)
{
  double v3; // xmm2_8
  unsigned __int8 v6; // di
  __int64 v7; // r15
  __int64 v8; // r13
  int v9; // esi
  __int64 v10; // r9
  double v11; // xmm2_8
  char v13[24]; // [rsp+20h] [rbp-E0h] BYREF
  unsigned int v14; // [rsp+38h] [rbp-C8h] BYREF
  unsigned int v15; // [rsp+3Ch] [rbp-C4h]
  _QWORD v16[30]; // [rsp+50h] [rbp-B0h] BYREF
  int v17; // [rsp+158h] [rbp+58h] BYREF
  __int64 v18; // [rsp+168h] [rbp+68h] BYREF

  sub_4E28(0x4000000000000LL, "%a Entry\n", v3);
  sub_320(v16, 0xB8u, 0);
  sub_2798(&v18);
  sub_320(v13, 0x18u, 0);
  v18 = sub_64F4(v18);
  v6 = 0;
  v7 = sub_28D4(0, &v18);
  if ( a2 != 0 )
  {
    v8 = v18;
    v9 = 0;
    do
    {
      sub_320(v13, 0x18u, 0);
      *(_DWORD *)v13 = v9;
      v17 = *(_DWORD *)(v8 + 14);
      sub_4E28(0x2000000, aNbiosmuservice);
      if ( (unsigned int)sub_65C0(&v17, 9, v13) == 1 )
      {
        sub_340((char *)&v14, v13, 0x18u);
        v16[v6] = v15;
        sub_4E28(0x4000000000000LL, "CacWeightsOrg[%d] = %x\n", v9, LODWORD(v16[0]));
        sub_4E28(0x4000000000000LL, "RxSmuMessageResponse[0] = %x\n", v14);
        sub_4E28(0x4000000000000LL, "RxSmuMessageResponse[1] = %x\n", v15);
        v10 = v14 | (v16[v6] << 32);
        v16[v6] = v10;
        sub_4E28(0x4000000000000LL, "CacWeights[%d] = %llx\n", v9, v10);
        if ( 8 * a2 != 0 && a3 != (char *)v16 )
          sub_340(a3, (char *)v16, 8 * a2);
        sub_4E28(0x4000000000000LL, "ApmWeights[0] = %llx\n", *(_QWORD *)a3);
      }
      else
      {
        v7 = 0x8000000000000002uLL;
        sub_4E28(0x4000000000000LL, aInstanceidNotF);
      }
      v9 = ++v6;
    }
    while ( v6 < a2 );
  }
  sub_4E28(0x4000000000000LL, "mCacWeightsMod[%d] = %llx\n", v6, v16[v6]);
  sub_4E28(0x4000000000000LL, "%a Exit Status = %d\n", v11, v7);
  return v7;
}
