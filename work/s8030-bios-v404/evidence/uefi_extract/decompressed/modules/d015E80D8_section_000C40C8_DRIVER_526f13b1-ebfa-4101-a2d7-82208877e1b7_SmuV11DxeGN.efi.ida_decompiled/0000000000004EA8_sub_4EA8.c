char __fastcall sub_4EA8(int a1, unsigned __int16 a2, unsigned __int16 *a3)
{
  int v3; // ecx
  int v4; // ecx
  int v5; // ecx
  int v6; // ecx
  int v7; // ecx
  unsigned int v8; // eax

  v3 = a1 - 1;
  if ( v3 != 0 )
  {
    v4 = v3 - 1;
    if ( v4 == 0 )
    {
LABEL_8:
      LOWORD(v8) = *a3;
      __outword(a2, *a3);
      return v8;
    }
    v5 = v4 - 1;
    if ( v5 == 0 )
    {
LABEL_7:
      v8 = *(_DWORD *)a3;
      __outdword(a2, *(_DWORD *)a3);
      return v8;
    }
    v6 = v5 - 126;
    if ( v6 != 0 )
    {
      v7 = v6 - 1;
      if ( v7 == 0 )
        goto LABEL_8;
      if ( v7 == 1 )
        goto LABEL_7;
      return v8;
    }
  }
  LOBYTE(v8) = *(_BYTE *)a3;
  __outbyte(a2, *(_BYTE *)a3);
  return v8;
}
