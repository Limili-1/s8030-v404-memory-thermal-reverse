__int64 __fastcall sub_206C(__int64 a1, __int64 a2, double a3)
{
  __int64 v3; // rax
  _DWORD *v4; // rbx
  double v5; // xmm2_8
  double v6; // xmm2_8
  __int64 v8; // [rsp+40h] [rbp+8h] BYREF
  int v9; // [rsp+48h] [rbp+10h] BYREF

  sub_4E28(0x4000000000000LL, "%a Start\n", a3);
  v3 = qword_A280;
  if ( qword_A280 == 0 )
  {
    sub_2798(&v8);
    v3 = sub_64F4(v8);
    qword_A280 = v3;
  }
  sub_4D00((unsigned __int8)(*(_DWORD *)(v3 + 14) >> 20), (*(unsigned __int8 *)(v3 + 12) << 20) + 330367720, &v8);
  sub_4D00(
    (unsigned __int8)(*(_DWORD *)(qword_A280 + 14) >> 20),
    (*(unsigned __int8 *)(qword_A280 + 12) << 20) + 330367724,
    &v9);
  v4 = (_DWORD *)(((unsigned __int64)(unsigned __int16)v9 << 32) | (((unsigned int)v8 & 0xFFFFFF00) + 66880));
  sub_4E28(0x4000000000000LL, "%a : %x = %x\n", v5, (v8 & 0xFFFFFF00) + 66880, *v4);
  qword_A288 = (__int64)v4;
  return sub_4E28(0x4000000000000LL, "%a Exit\n", v6);
}
