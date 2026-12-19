__int64 __fastcall sub_4DCC(unsigned __int8 a1, int a2, int a3, int a4)
{
  int v9; // [rsp+40h] [rbp+18h] BYREF

  sub_4D00(a1, a2, (__int16 *)&v9);
  v9 = a4 | a3 & v9;
  return sub_4D5C(a1, a2, &v9, 0);
}
