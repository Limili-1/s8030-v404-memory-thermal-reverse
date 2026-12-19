unsigned __int64 __fastcall sub_4FB0(_QWORD *a1, _QWORD *a2)
{
  __int64 v2; // rax
  __int64 v3; // r8
  unsigned __int64 v4; // r10
  _QWORD *v5; // r11
  _QWORD *i; // r9

  v2 = qword_A298;
  v3 = 0;
  *a2 = 0;
  v4 = *(_QWORD *)(v2 + 104);
  if ( v4 == 0 )
    return 0x800000000000000EuLL;
  v5 = *(_QWORD **)(v2 + 112);
  for ( i = v5; *a1 != *i || a1[1] != i[1]; i += 3 )
  {
    if ( ++v3 >= v4 )
      return 0x800000000000000EuLL;
  }
  *a2 = v5[3 * v3 + 2];
  return 0;
}
