__int64 __fastcall sub_1BD8(__int64 a1, unsigned int a2, unsigned int a3, __int64 a4)
{
  __int64 v6; // rbx
  _QWORD v8[3]; // [rsp+20h] [rbp-18h] BYREF

  v6 = sub_28D4(a2, v8);
  if ( v6 == 0 )
    sub_4D5C((unsigned __int8)(*(_DWORD *)(v8[0] + 14LL) >> 20), a3, a4, 1);
  return v6;
}
