__int64 __fastcall sub_4D5C(unsigned __int8 a1, int a2, _WORD *a3, int a4)
{
  unsigned __int8 v5; // r10
  __int64 result; // rax
  unsigned int v7; // r8d

  if ( byte_A2E8 != 0 )
  {
    v5 = 0;
    while ( 1 )
    {
      if ( *((_BYTE *)&unk_73A0 + 16 * v5 + 8) != 0 )
      {
        result = a2 & 0xFFF00000;
        if ( (_DWORD)result == *((_DWORD *)&unk_73A0 + 4 * v5 + 3) )
          break;
      }
      if ( ++v5 >= 0x24u )
        goto LABEL_6;
    }
  }
  else
  {
LABEL_6:
    v7 = 3;
    if ( a4 == 1 )
      v7 = 131;
    return sub_4B8C((a1 << 20) | 0xB8u, a2, v7, a3);
  }
  return result;
}
