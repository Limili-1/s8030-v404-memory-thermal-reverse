__int64 __fastcall sub_28D4(int a1, __int64 *a2)
{
  __int64 result; // rax
  __int64 v5; // rax
  __int64 v6; // r9
  unsigned __int64 v7; // rdx
  __int64 v8; // [rsp+40h] [rbp+18h] BYREF

  result = sub_4FB0(&unk_7250, &v8);
  if ( result >= 0 )
  {
    v5 = sub_5830(&unk_7230, v8);
    if ( v5 != 0 )
    {
      v6 = sub_64F4(v5 + 24);
      v7 = 0x8000000000000002uLL;
      while ( v6 != 0 )
      {
        if ( *(unsigned __int8 *)(v6 + 10) == a1 )
        {
          v7 = 0;
          break;
        }
        if ( (*(_DWORD *)v6 & 0x20000000) != 0 )
          v6 = 0;
        else
          v6 += *(unsigned __int16 *)(v6 + 6);
      }
      *a2 = v6;
      return v7;
    }
    else
    {
      return 0x800000000000000EuLL;
    }
  }
  return result;
}
