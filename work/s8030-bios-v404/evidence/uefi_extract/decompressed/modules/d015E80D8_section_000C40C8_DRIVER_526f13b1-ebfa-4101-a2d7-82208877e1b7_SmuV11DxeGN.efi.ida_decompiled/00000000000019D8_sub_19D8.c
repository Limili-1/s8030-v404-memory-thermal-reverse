__int64 __fastcall sub_19D8(__int64 a1, unsigned int a2, unsigned int a3, char *a4, char *a5)
{
  double v5; // xmm2_8
  __int64 v9; // rsi
  double v10; // xmm2_8
  int v11; // eax
  int v12; // ebx
  int v13; // ebx
  int v14; // ebx
  int v15; // ebx
  __int64 v17; // [rsp+20h] [rbp-28h] BYREF
  char v18[32]; // [rsp+28h] [rbp-20h] BYREF

  sub_4E28(0x4000000000000LL, "%a Entry\n", v5);
  v9 = sub_28D4(a2, &v17);
  if ( v9 == 0 )
  {
    sub_4E28(0x4000000000000LL, aGnbhandleFound);
    if ( v18 != a4 )
      sub_340(v18, a4, 0x18u);
    LODWORD(v17) = *(_DWORD *)(v17 + 14);
    sub_4E28(0x2000000, aNbiosmuservice);
    if ( a3 <= 0x49 )
    {
      v11 = sub_65C0(&v17, a3, v18);
      v12 = v11;
      if ( v11 != 1 )
      {
        v9 = 0x8000000000000002uLL;
        sub_4E28(0x4000000000000LL, "SMU service return(0x%x)\n", v11);
        v13 = v12 - 252;
        if ( v13 != 0 )
        {
          v14 = v13 - 1;
          if ( v14 != 0 )
          {
            v15 = v14 - 1;
            if ( v15 != 0 )
            {
              if ( v15 == 1 )
                sub_4E28(0x4000000000000LL, aSmuServiceRequ_0, a3);
              else
                sub_4E28(0x4000000000000LL, aSmuServiceRequ, a3);
            }
            else
            {
              sub_4E28(0x4000000000000LL, aSmuServiceRequ_1, a3);
            }
          }
          else
          {
            sub_4E28(0x4000000000000LL, aSmuServiceRequ_2, a3);
          }
        }
        else
        {
          sub_4E28(0x4000000000000LL, aSmuServiceRequ_3, a3);
        }
        goto LABEL_18;
      }
    }
    else
    {
      sub_4E28(0x100000, aNbiosmuservice_0);
    }
    if ( a5 != v18 )
      sub_340(a5, v18, 0x18u);
  }
LABEL_18:
  sub_4E28(0x4000000000000LL, "%a Exit Status = %d\n", v10, v9);
  return v9;
}
