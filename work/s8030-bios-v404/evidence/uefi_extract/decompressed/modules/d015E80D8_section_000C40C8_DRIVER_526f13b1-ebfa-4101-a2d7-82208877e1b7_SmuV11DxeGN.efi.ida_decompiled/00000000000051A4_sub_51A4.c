__int64 __fastcall sub_51A4(int a1, unsigned __int8 *a2)
{
  __int64 v2; // r8
  int v3; // ecx
  int v4; // ecx
  int v5; // ecx

  v2 = 0;
  v3 = a1 - 1;
  if ( v3 == 0 )
    return *a2;
  v4 = v3 - 1;
  if ( v4 == 0 )
    return *(unsigned __int16 *)a2;
  v5 = v4 - 1;
  if ( v5 == 0 )
    return *(unsigned int *)a2;
  if ( v5 == 1 )
    return *(_QWORD *)a2;
  return v2;
}
