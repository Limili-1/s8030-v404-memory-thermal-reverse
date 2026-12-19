__int64 __fastcall sub_64F4(__int64 a1)
{
  __int64 v1; // rdx

  if ( (*(_DWORD *)a1 & 0x2000000) != 0 )
    return a1;
  v1 = 0;
  while ( *(_WORD *)(a1 + 8) != 0 )
  {
    a1 += *(unsigned __int16 *)(a1 + 8);
    if ( (*(_DWORD *)a1 & 0x2000000) != 0 )
      return a1;
  }
  return v1;
}
