unsigned __int64 __fastcall sub_360(_BYTE *a1, _BYTE *a2, __int64 a3)
{
  bool v6; // zf

  do
  {
    if ( a3 == 0 )
      break;
    v6 = *a1++ == *a2++;
    --a3;
  }
  while ( v6 );
  return (unsigned __int8)*(a1 - 1) - (unsigned __int64)(unsigned __int8)*(a2 - 1);
}
