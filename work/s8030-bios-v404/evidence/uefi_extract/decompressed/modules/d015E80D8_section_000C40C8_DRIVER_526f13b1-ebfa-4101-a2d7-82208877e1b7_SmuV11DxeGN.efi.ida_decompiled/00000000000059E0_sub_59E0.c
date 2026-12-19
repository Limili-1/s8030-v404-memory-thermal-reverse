__int64 __fastcall sub_59E0(__int64 a1)
{
  __int64 *v1; // rdx

  v1 = *(__int64 **)qword_A300;
  if ( *(_QWORD *)qword_A300 == qword_A300 )
  {
LABEL_5:
    v1 = nullptr;
  }
  else
  {
    while ( *((_DWORD *)v1 + 5) != *(_DWORD *)a1 || *((_DWORD *)v1 + 4) != 1346454856 )
    {
      v1 = (__int64 *)*v1;
      if ( v1 == (__int64 *)qword_A300 )
        goto LABEL_5;
    }
  }
  if ( v1 != nullptr )
  {
    *(_QWORD *)(a1 + 8) = v1 + 4;
    *(_DWORD *)(a1 + 4) = *((_DWORD *)v1 + 6);
    return 0;
  }
  else
  {
    *(_QWORD *)(a1 + 8) = 0;
    *(_DWORD *)(a1 + 4) = 0;
    return 2;
  }
}
