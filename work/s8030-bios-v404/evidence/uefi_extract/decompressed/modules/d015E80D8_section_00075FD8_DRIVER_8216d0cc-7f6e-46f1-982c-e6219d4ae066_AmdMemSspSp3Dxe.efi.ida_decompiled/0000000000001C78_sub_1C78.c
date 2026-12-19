__int64 sub_1C78()
{
  __int64 v0; // rcx
  __int64 v1; // rax
  unsigned __int64 v2; // r8
  _QWORD *v3; // r9
  _QWORD *i; // rdx

  v0 = qword_3B78;
  v1 = 0;
  if ( qword_3B78 == 0 )
  {
    v0 = 0;
    qword_3B78 = 0;
    v2 = *(_QWORD *)(qword_3B40 + 104);
    if ( v2 != 0 )
    {
      v3 = *(_QWORD **)(qword_3B40 + 112);
      for ( i = v3; qword_3020 != *i || qword_3028 != i[1]; i += 3 )
      {
        if ( ++v1 >= v2 )
          return v0;
      }
      v0 = v3[3 * v1 + 2];
      qword_3B78 = v0;
    }
  }
  return v0;
}
