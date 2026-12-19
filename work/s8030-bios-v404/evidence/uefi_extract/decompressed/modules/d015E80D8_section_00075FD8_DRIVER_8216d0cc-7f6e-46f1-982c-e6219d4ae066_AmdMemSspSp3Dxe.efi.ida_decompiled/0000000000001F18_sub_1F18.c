__int64 *__fastcall sub_1F18(__int64 a1)
{
  __int64 v1; // rcx
  __int64 *v2; // rbx
  __int64 v4; // rax

  v2 = (__int64 *)sub_272C(a1, 24);
  if ( v2 == nullptr )
    return nullptr;
  v4 = sub_272C(v1, 512);
  *v2 = v4;
  if ( v4 == 0 )
  {
    (*(void (__fastcall **)(__int64 *))(qword_3B48 + 72))(v2);
    return nullptr;
  }
  v2[2] = 0;
  v2[1] = 512;
  return v2;
}
