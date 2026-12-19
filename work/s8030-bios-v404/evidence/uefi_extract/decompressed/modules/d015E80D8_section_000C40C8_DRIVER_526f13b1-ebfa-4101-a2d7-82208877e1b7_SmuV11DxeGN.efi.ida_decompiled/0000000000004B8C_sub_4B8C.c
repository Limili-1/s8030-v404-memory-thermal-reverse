__int64 __fastcall sub_4B8C(unsigned int a1, int a2, unsigned int a3, _WORD *a4)
{
  int v7; // ebx
  int v9; // [rsp+38h] [rbp+10h] BYREF

  v9 = a2;
  v7 = (unsigned __int8)sub_4F78(a3);
  sub_49C0(a1, a3, &v9);
  return sub_49C0(v7 + a1, a3, a4);
}
