__int64 sub_6FC0()
{
  int v1; // [rsp+30h] [rbp-18h] BYREF
  unsigned int v2; // [rsp+34h] [rbp-14h] BYREF
  int v3; // [rsp+38h] [rbp-10h] BYREF
  _DWORD v4[3]; // [rsp+3Ch] [rbp-Ch] BYREF

  sub_3E0(0x8000001E, &v1, &v2, &v3, v4);
  return (v2 >> 8) + 1;
}
