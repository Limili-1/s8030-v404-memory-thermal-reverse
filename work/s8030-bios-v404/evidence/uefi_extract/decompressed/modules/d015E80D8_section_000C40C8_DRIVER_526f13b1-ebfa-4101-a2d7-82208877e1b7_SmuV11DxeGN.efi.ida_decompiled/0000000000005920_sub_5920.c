__int64 __fastcall sub_5920(unsigned int *a1, __int64 a2)
{
  unsigned int v4; // ebx
  signed __int64 v5; // rsi
  unsigned __int64 v6; // rdx
  void *v7; // rcx
  _DWORD v8[3]; // [rsp+20h] [rbp-28h] BYREF
  char v9; // [rsp+2Ch] [rbp-1Ch]
  char v10; // [rsp+2Dh] [rbp-1Bh]
  unsigned int v11[6]; // [rsp+30h] [rbp-18h] BYREF
  __int64 v12; // [rsp+58h] [rbp+10h] BYREF

  v12 = a2;
  if ( (unsigned __int8)(*((_BYTE *)a1 + 8) - 1) > 7u )
    return 1;
  v11[0] = a1[1];
  v4 = 0;
  if ( (unsigned int)sub_59E0(v11) == 0 )
    return 2;
  v8[1] = a1[1];
  v8[2] = *a1;
  v9 = *((_BYTE *)a1 + 8);
  *(_QWORD *)((char *)a1 + 9) = 0;
  v8[0] = 1346454856;
  v10 = 1;
  v5 = sub_586C((__int64)v8, &v12);
  if ( v5 >= 0 )
  {
    v6 = *a1;
    v7 = (void *)(v12 + 32);
    *(_QWORD *)((char *)a1 + 9) = v12 + 32;
    if ( v6 != 0 )
      sub_320(v7, v6, 0);
  }
  if ( v5 < 0 )
    return 7;
  return v4;
}
