char __fastcall sub_4F78(int a1)
{
  int v1; // ecx
  int v2; // ecx
  int v3; // ecx
  int v4; // ecx
  int v5; // ecx
  int v6; // ecx
  int v7; // ecx

  v1 = a1 - 1;
  if ( v1 != 0 )
  {
    v2 = v1 - 1;
    if ( v2 == 0 )
      return 2;
    v3 = v2 - 1;
    if ( v3 == 0 )
      return 4;
    v4 = v3 - 1;
    if ( v4 == 0 )
      return 8;
    v5 = v4 - 125;
    if ( v5 != 0 )
    {
      v6 = v5 - 1;
      if ( v6 != 0 )
      {
        v7 = v6 - 1;
        if ( v7 != 0 )
        {
          if ( v7 != 1 )
            return 0;
          return 8;
        }
        return 4;
      }
      return 2;
    }
  }
  return 1;
}
