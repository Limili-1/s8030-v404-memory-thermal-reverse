__int64 sub_5328()
{
  __int64 v0; // rcx

  v0 = *(_QWORD *)(qword_A2C8 + 8);
  if ( *(_DWORD *)v0 != 1412649793 )
  {
    sub_4E28(0x4000000000000LL, aAmds3libTableS);
    return 7;
  }
  if ( *(_DWORD *)(v0 + *(_QWORD *)(v0 + 32)) != 22382660 )
  {
    sub_4E28(0x4000000000000LL, aAmds3libTableB);
    return 7;
  }
  return 0;
}
