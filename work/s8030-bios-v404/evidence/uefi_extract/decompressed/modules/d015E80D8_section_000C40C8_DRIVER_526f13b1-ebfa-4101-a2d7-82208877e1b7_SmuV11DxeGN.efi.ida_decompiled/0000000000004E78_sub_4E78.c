char __fastcall sub_4E78(int a1, unsigned __int16 a2, _WORD *a3)
{
  int v3; // ecx
  int v4; // ecx
  int v5; // ecx
  int v6; // ecx
  int v7; // ecx
  unsigned __int32 v8; // eax

  v3 = a1 - 1;
  if ( v3 != 0 )
  {
    v4 = v3 - 1;
    if ( v4 == 0 )
    {
LABEL_8:
      LOWORD(v8) = __inword(a2);
      *a3 = v8;
      return v8;
    }
    v5 = v4 - 1;
    if ( v5 == 0 )
    {
LABEL_7:
      v8 = __indword(a2);
      *(_DWORD *)a3 = v8;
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
  LOBYTE(v8) = __inbyte(a2);
  *(_BYTE *)a3 = v8;
  return v8;
}
