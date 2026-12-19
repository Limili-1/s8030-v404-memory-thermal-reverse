__int64 __fastcall sub_1CE4(__int64 a1)
{
  __int64 v2; // rax
  __int64 v3; // rdi
  __int64 result; // rax
  __int64 v5; // rsi
  _BYTE *v6; // rbx
  _BYTE *v7; // r9
  __int64 v8; // r8
  __int64 v9; // rax
  _WORD v10[8]; // [rsp+40h] [rbp-28h] BYREF

  v10[0] = 0;
  v2 = sub_2614();
  v3 = v2;
  if ( v2 == 0 )
    return 0;
  v5 = 0x8000000000000002uLL;
  v6 = (_BYTE *)v2;
  while ( *v6 != 0 )
  {
    v7 = v6;
    if ( *v6 != 0 )
    {
      do
      {
        if ( *v6 == 59 )
          break;
        ++v6;
      }
      while ( *v6 != 0 );
      if ( *v6 != 0 )
        *v6++ = 0;
    }
    v8 = 0;
    do
      ++v8;
    while ( aXUefi[v8] != 0 );
    if ( sub_26F0(v7) != 0 )
    {
      v9 = v10[0] != 0
         ? (*(__int64 (__fastcall **)(__int64, __int64))(qword_3B50 + 16))(qword_3B50, a1)
         : (*(__int64 (__fastcall **)(__int64, __int64, _WORD *))qword_3B50)(qword_3B50, a1, v10);
      v5 = v9;
      if ( v9 < 0 )
        break;
    }
  }
  (*(void (__fastcall **)(__int64))(qword_3B48 + 72))(v3);
  result = 0;
  if ( v5 >= 0 )
    return v10[0];
  return result;
}
