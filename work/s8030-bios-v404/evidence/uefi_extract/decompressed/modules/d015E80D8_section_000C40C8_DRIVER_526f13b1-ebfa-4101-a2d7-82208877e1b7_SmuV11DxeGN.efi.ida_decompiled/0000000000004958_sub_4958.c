__int64 sub_4958()
{
  __int64 result; // rax

  result = qword_A2B0;
  if ( qword_A2B0 == 0 )
  {
    (*(void (__fastcall **)(void *, _QWORD, __int64 *))(qword_A2A0 + 320))(&unk_7150, 0, &qword_A2B0);
    return qword_A2B0;
  }
  return result;
}
