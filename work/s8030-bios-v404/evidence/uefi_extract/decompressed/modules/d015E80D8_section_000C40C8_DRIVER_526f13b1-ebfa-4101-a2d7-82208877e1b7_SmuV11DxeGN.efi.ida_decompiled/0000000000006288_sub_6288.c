unsigned __int64 __fastcall sub_6288(_QWORD *a1)
{
  __int64 v3; // rax
  __int64 v4; // rax

  if ( a1 == nullptr )
    return 0x8000000000000003uLL;
  *a1 = 0;
  v3 = sub_5800();
  v4 = sub_5830(qword_7280, v3);
  if ( v4 == 0 )
    return 0x8000000000000003uLL;
  *a1 = v4 + 24;
  return 0;
}
