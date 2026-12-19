unsigned __int64 sub_1C54(_BYTE *a1, unsigned __int64 a2, __int16 a3, char *a4, ...)
{
  va_list va; // [rsp+60h] [rbp+28h] BYREF

  va_start(va, a4);
  return sub_F28(a1, a2, a3, (unsigned __int8 *)a4, (unsigned __int16 *)va);
}
