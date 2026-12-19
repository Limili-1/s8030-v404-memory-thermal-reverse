__int64 __fastcall sub_5B30(__int64 a1)
{
  unsigned __int8 v2; // [rsp+20h] [rbp-18h]
  __int64 i; // [rsp+28h] [rbp-10h]

  v2 = 0;
  for ( i = 0; *(_QWORD *)(a1 + 8 * i) != 0; ++i )
  {
    if ( (**(unsigned __int8 (***)(void))(a1 + 8 * i))() != 0 )
      v2 = 1;
  }
  return v2;
}
