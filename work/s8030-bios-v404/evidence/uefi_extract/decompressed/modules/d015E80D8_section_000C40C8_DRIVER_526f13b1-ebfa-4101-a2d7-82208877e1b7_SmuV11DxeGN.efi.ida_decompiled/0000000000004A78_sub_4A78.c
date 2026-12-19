void __fastcall sub_4A78(unsigned int a1, int a2, __int16 *a3)
{
  int v3; // edx
  int v4; // edx
  int v5; // edx
  int v6; // edx
  int v7; // edx
  int v8; // eax
  __int16 v9; // ax
  char v10; // al

  v3 = a2 - 1;
  if ( v3 != 0 )
  {
    v4 = v3 - 1;
    if ( v4 == 0 )
    {
LABEL_11:
      if ( a1 < 0x10000000uLL )
        v9 = *(_WORD *)(a1 + 0xE0000000LL);
      else
        v9 = -1;
      *a3 = v9;
      return;
    }
    v5 = v4 - 1;
    if ( v5 == 0 )
    {
LABEL_7:
      if ( a1 < 0x10000000uLL )
        v8 = *(_DWORD *)(a1 + 0xE0000000LL);
      else
        v8 = -1;
      *(_DWORD *)a3 = v8;
      return;
    }
    v6 = v5 - 126;
    if ( v6 != 0 )
    {
      v7 = v6 - 1;
      if ( v7 != 0 )
      {
        if ( v7 != 1 )
          return;
        goto LABEL_7;
      }
      goto LABEL_11;
    }
  }
  if ( a1 < 0x10000000uLL )
    v10 = *(_BYTE *)(a1 + 0xE0000000LL);
  else
    v10 = -1;
  *(_BYTE *)a3 = v10;
}
