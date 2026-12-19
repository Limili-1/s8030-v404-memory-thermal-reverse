char *__fastcall sub_6F70(__int64 a1, unsigned __int64 a2)
{
  __int64 v3; // rax
  char *v4; // rcx
  char *v6; // [rsp+40h] [rbp+18h] BYREF

  v3 = (*(__int64 (__fastcall **)(__int64, unsigned __int64, char **))(qword_A2A0 + 64))(6, a2, &v6);
  v4 = v6;
  if ( v3 < 0 )
    v4 = nullptr;
  v6 = v4;
  if ( v4 != nullptr && a2 != 0 )
    return sub_300(v4, a2);
  return v4;
}
