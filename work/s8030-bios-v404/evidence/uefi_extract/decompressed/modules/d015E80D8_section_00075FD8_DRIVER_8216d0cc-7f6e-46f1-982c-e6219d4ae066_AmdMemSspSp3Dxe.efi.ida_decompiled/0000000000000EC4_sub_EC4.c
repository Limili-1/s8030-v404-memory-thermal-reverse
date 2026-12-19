__int64 sub_EC4(int a1, unsigned __int64 a2, int a3, ...)
{
  va_list va; // [rsp+58h] [rbp+20h] BYREF

  va_start(va, a3);
  return sub_F28(a1, a2 >> 1, 320, a3, (__int64)va);
}
