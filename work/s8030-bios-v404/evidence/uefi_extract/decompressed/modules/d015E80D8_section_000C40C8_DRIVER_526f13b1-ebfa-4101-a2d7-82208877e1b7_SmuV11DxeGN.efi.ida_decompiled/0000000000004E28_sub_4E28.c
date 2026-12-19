__int64 sub_4E28(__int64 a1, const char *a2, ...)
{
  __int64 result; // rax
  _QWORD v4[3]; // [rsp+20h] [rbp-18h] BYREF
  va_list va; // [rsp+50h] [rbp+18h] BYREF

  va_start(va, a2);
  result = (*(__int64 (__fastcall **)(void *, _QWORD, _QWORD *))(qword_A2A0 + 320))(&unk_71A0, 0, v4);
  if ( result >= 0 )
    return (*(__int64 (__fastcall **)(__int64, const char *, char *))v4[0])(a1, a2, (char *)va);
  return result;
}
