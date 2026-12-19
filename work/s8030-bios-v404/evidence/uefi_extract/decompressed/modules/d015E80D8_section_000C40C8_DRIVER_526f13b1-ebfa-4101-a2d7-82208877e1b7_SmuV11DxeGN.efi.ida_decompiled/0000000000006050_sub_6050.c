__int64 __fastcall sub_6050(unsigned __int16 *a1, __int64 a2, __int64 a3)
{
  __int64 result; // rax
  __int64 v4; // [rsp+20h] [rbp-18h]
  unsigned __int16 *v5; // [rsp+40h] [rbp+8h]

  v5 = a1;
  if ( a3 != 0 && a1 != nullptr )
  {
    sub_4EA8(2, 0xFFEDu, a1);
    while ( 1 )
    {
      v4 = a2;
      result = --a2;
      if ( v4 == 0 )
        break;
      if ( *(unsigned __int16 *)(a3 + 8) >= (int)*(unsigned __int16 *)(a3 + 6) )
      {
        sub_70C0(3233782220LL, (unsigned int)(a3 + 513), *(unsigned __int16 *)(a3 + 6));
        *(_WORD *)(a3 + 8) = 0;
      }
      *(_BYTE *)(a3 + (unsigned __int16)(*(_WORD *)(a3 + 8))++ + 513) = *(_BYTE *)v5;
      v5 = (unsigned __int16 *)((char *)v5 + 1);
    }
  }
  return result;
}
