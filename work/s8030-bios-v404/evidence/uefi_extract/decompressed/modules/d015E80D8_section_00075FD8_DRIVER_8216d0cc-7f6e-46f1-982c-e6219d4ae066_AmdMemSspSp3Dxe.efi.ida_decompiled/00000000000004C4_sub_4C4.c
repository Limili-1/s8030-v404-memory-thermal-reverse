char __fastcall sub_4C4(__int64 *a1, __int64 *a2, __int16 a3)
{
  __int64 v6; // rax
  __int64 v7; // rax
  __int64 v8; // rax
  __int64 v9; // rcx
  __int64 v10; // rax

  v6 = sub_1F18();
  *a1 = v6;
  if ( v6 != 0
    && (v7 = sub_1F18(), *a2 = v7, v7 != 0)
    && (v8 = sub_2058(*a1)) != 0
    && (v9 = *a2, *(_BYTE *)(v8 + 18) = 0, *(_WORD *)(v8 + 19) = a3, (v10 = sub_2058(v9)) != 0) )
  {
    *(_BYTE *)(v10 + 18) = 0;
    *(_WORD *)(v10 + 19) = 8739;
    return 1;
  }
  else
  {
    if ( *a1 != 0 )
      sub_1F6C();
    if ( *a2 != 0 )
      sub_1F6C();
    return 0;
  }
}
