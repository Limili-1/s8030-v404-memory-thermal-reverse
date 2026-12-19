__int64 __fastcall sub_1C30(__int64 a1, unsigned int a2, unsigned int a3, int a4, int a5)
{
  __int64 v7; // rdi
  __int64 v8; // rbx
  int v10; // [rsp+20h] [rbp-18h] BYREF
  __int64 v11; // [rsp+28h] [rbp-10h] BYREF

  v7 = sub_28D4(a2, &v11);
  if ( v7 == 0 )
  {
    v8 = v11;
    sub_4D00((unsigned __int8)(*(_DWORD *)(v11 + 14) >> 20), a3, &v10);
    v10 = a5 | a4 & v10;
    sub_4D5C((unsigned __int8)(*(_DWORD *)(v8 + 14) >> 20), a3, &v10, 1);
  }
  return v7;
}
