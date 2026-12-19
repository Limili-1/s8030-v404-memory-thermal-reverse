__int64 __fastcall sub_26F0(_BYTE *a1, __int64 a2, unsigned __int64 a3)
{
  char *v3; // rdx

  v3 = aXUefi;
  if ( a3 == 0 )
    return 0;
  while ( *a1 != 0 && *v3 != 0 && *a1 == *v3 && a3 > 1 )
  {
    ++a1;
    ++v3;
    --a3;
  }
  return (char)*a1 - *v3;
}
