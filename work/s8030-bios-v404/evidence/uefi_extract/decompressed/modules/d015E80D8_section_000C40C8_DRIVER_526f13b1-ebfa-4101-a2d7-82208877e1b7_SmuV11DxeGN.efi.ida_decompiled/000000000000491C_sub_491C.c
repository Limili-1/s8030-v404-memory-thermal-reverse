__int64 sub_491C()
{
  __int64 result; // rax

  result = qword_A2A8;
  if ( qword_A2A8 == 0 )
  {
    (*(void (__fastcall **)(void *, _QWORD, __int64 *))(qword_A2A0 + 320))(&unk_71D0, 0, &qword_A2A8);
    return qword_A2A8;
  }
  return result;
}
