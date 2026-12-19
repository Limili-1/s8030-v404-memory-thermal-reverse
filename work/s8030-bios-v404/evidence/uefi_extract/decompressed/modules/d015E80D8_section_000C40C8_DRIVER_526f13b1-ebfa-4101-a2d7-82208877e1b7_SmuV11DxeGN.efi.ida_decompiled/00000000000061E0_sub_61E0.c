char __fastcall sub_61E0(unsigned __int16 *a1, __int64 a2)
{
  int v3; // [rsp+20h] [rbp-28h] BYREF
  __int64 v4; // [rsp+28h] [rbp-20h]
  unsigned __int16 *v5; // [rsp+30h] [rbp-18h]

  v3 = 1599296594;
  sub_4EA8(3, word_7A7C, (unsigned __int16 *)&v3);
  while ( 1 )
  {
    v4 = a2--;
    if ( v4 == 0 )
      break;
    v5 = a1;
    sub_4EA8(1, word_7A7C, a1);
    a1 = (unsigned __int16 *)((char *)a1 + 1);
  }
  v3 = 1598377540;
  return sub_4EA8(3, word_7A7C, (unsigned __int16 *)&v3);
}
