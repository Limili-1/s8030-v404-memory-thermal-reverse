__int64 __fastcall sub_51D4(int a1)
{
  int v1; // ecx
  int v2; // ecx
  int v3; // ecx

  v1 = a1 - 1;
  if ( v1 != 0 )
  {
    v2 = v1 - 1;
    if ( v2 == 0 )
      return 1;
    v3 = v2 - 1;
    if ( v3 == 0 )
      return 2;
    if ( v3 == 1 )
      return 3;
  }
  return 0;
}
