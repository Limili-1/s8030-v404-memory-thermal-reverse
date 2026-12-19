void __fastcall sub_4D00(unsigned __int8 a1, int a2, __int16 *a3)
{
  unsigned __int8 v3; // r9

  if ( byte_A2E8 != 0 )
  {
    v3 = 0;
    while ( *((_BYTE *)&unk_73A0 + 16 * v3 + 8) == 0 || (a2 & 0xFFF00000) != *((_DWORD *)&unk_73A0 + 4 * v3 + 3) )
    {
      if ( ++v3 >= 0x24u )
        goto LABEL_6;
    }
  }
  else
  {
LABEL_6:
    sub_4B30((a1 << 20) | 0xB8, a2, 3u, a3);
  }
}
