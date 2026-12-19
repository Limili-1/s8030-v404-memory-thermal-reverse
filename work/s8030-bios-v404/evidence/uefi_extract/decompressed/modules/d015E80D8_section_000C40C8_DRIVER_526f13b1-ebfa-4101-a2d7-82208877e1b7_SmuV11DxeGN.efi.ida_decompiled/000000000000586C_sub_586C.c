unsigned __int64 __fastcall sub_586C(__int64 a1, __int64 *a2)
{
  __int64 v4; // rax
  __int64 v5; // rbx
  bool v6; // zf
  __int64 v8; // rcx
  __int64 *v9; // rax
  __int64 v10; // [rsp+30h] [rbp+8h] BYREF

  if ( *(_BYTE *)(a1 + 12) == 8 )
  {
    v4 = (*(__int64 (__fastcall **)(__int64, __int64, __int64 *))(qword_A2A0 + 64))(
           6,
           *(unsigned int *)(a1 + 8) + 32LL,
           &v10);
    v5 = v10;
    if ( v4 < 0 )
      v5 = 0;
    v10 = v5;
    v6 = v5 == 0;
  }
  else
  {
    v5 = sub_6F3C(*(unsigned int *)(a1 + 8) + 32LL);
    v6 = v5 == 0;
  }
  if ( v6 )
    return 0x8000000000000003uLL;
  *a2 = v5;
  if ( v5 + 16 != a1 )
    sub_340((char *)(v5 + 16), (char *)a1, 0x10u);
  v8 = qword_A300;
  *(_QWORD *)v5 = qword_A300;
  v9 = *(__int64 **)(v8 + 8);
  *(_QWORD *)(v5 + 8) = v9;
  *v9 = v5;
  *(_QWORD *)(v8 + 8) = v5;
  return 0;
}
