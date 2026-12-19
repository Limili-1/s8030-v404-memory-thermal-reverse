__int64 __fastcall sub_1CB8(__int64 a1, unsigned int a2, unsigned int a3, char *a4)
{
  double v4; // xmm2_8
  __int64 v8; // rbx
  double v9; // xmm2_8
  int v10; // r14d
  __int64 v11; // r15
  unsigned int v12; // esi
  __int64 v14; // [rsp+20h] [rbp-38h] BYREF
  char v15[48]; // [rsp+28h] [rbp-30h] BYREF

  sub_4E28(0x4000000000000LL, "%a Entry\n", v4);
  v8 = sub_28D4(a2, &v14);
  if ( v8 == 0 )
  {
    sub_4E28(0x4000000000000LL, aGnbhandleFound);
    v10 = 0;
    if ( a3 != 0 )
    {
      v11 = v14;
      while ( 1 )
      {
        sub_320(v15, 0x18u, 0);
        *(_DWORD *)v15 = v10;
        LODWORD(v14) = *(_DWORD *)(v11 + 14);
        ++v10;
        sub_4E28(0x2000000, aNbiosmuservice);
        if ( (unsigned int)sub_65C0(&v14, 13, v15) != 1 )
          break;
        v12 = 4;
        if ( a3 < 4 )
          v12 = a3;
        if ( a4 != v15 )
          sub_340(a4, v15, a3);
        a4 += v12;
        a3 -= v12;
        if ( a3 == 0 )
          goto LABEL_12;
      }
      v8 = 0x8000000000000002uLL;
      sub_4E28(0x4000000000000LL, aSmurequestfail);
    }
  }
LABEL_12:
  sub_4E28(0x4000000000000LL, "%a Exit Status = %d\n", v9, v8);
  return v8;
}
