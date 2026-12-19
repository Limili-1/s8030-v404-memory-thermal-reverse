__int64 sub_5B90()
{
  unsigned __int8 i; // [rsp+20h] [rbp-18h]

  if ( (unsigned __int8)sub_5B30((__int64)off_75F8) != 0 )
  {
    for ( i = 0; off_75F8[i] != nullptr; ++i )
    {
      if ( (unsigned __int8)(*off_75F8[i])() != 0 )
        off_75F8[i][1]();
    }
  }
  return 0;
}
