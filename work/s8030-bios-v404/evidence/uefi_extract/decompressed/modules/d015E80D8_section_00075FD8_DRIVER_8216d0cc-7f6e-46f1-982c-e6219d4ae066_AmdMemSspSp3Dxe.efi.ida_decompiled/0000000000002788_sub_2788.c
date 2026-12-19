char *__fastcall sub_2788(__int64 a1, unsigned __int64 a2, __int64 a3, char *a4)
{
  unsigned __int64 v6; // rdi
  char *v7; // rax
  char *v8; // rbx

  v6 = a3;
  v7 = (char *)sub_272C(a1, a3);
  v8 = v7;
  if ( v7 != nullptr )
  {
    if ( v6 != 0 )
      v8 = sub_340(v7, v6);
    if ( v8 != nullptr && a4 != nullptr )
    {
      if ( a2 < v6 )
        v6 = a2;
      if ( v6 != 0 && v8 != a4 )
        sub_300(v8, a4, v6);
      (*(void (__fastcall **)(char *))(qword_3B48 + 72))(a4);
    }
  }
  return v8;
}
