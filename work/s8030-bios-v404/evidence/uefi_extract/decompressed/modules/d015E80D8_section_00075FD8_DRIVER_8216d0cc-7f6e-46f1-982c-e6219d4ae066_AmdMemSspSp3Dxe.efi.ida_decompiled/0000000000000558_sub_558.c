__int64 __fastcall sub_558(__int64 a1, __int64 a2, unsigned __int16 *a3, unsigned __int16 a4, char a5)
{
  __int16 *v8; // r9
  __int64 v9; // rdx
  unsigned __int16 v10; // ax
  __int64 v11; // r8
  int v13; // [rsp+20h] [rbp-58h]
  _BYTE v14[64]; // [rsp+30h] [rbp-48h] BYREF

  v13 = a3[1];
  if ( a5 != 0 )
  {
    sub_EC4(v14, 64, a0x04x0x04x, *a3, v13);
  }
  else
  {
    v8 = aDisabled;
    if ( *(_BYTE *)a3 != 0 )
      v8 = aEnabled;
    sub_EC4(v14, 64, aS0x04x, v8, v13);
  }
  v10 = sub_1CE4(a1, v9, v14);
  return sub_20B0(a2, a4, v11, v10);
}
