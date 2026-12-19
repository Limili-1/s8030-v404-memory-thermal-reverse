__int64 __fastcall sub_5A94(unsigned __int8 *a1, __int64 a2)
{
  __int64 v2; // r8
  unsigned __int8 *v3; // r9
  __int16 v5; // r8
  unsigned __int8 v6; // al
  __int16 v7; // ax
  __int16 v8; // r10
  unsigned __int8 v9; // al
  __int16 v10; // ax
  unsigned __int64 v11; // r10

  v2 = a2;
  v3 = a1;
  if ( a1 == nullptr )
    return 0;
  if ( a2 == 0 )
  {
    v5 = -1;
    do
    {
      v6 = __inbyte(0x3FDu);
      if ( (v6 & 0x60) == 0x60 )
        break;
      v7 = v5--;
    }
    while ( v7 != 0 );
    return 0;
  }
LABEL_8:
  v8 = -1;
  while ( 1 )
  {
    v9 = __inbyte(0x3FDu);
    if ( (v9 & 0x60) == 0x60 )
      break;
    v10 = v8--;
    if ( v10 == 0 )
      return 0;
  }
  v11 = 0;
  while ( v2 != 0 )
  {
    __outbyte(0x3F8u, *v3);
    ++v11;
    --v2;
    ++v3;
    if ( v11 >= 0x10 )
    {
      if ( v2 != 0 )
        goto LABEL_8;
      return a2;
    }
  }
  return a2;
}
