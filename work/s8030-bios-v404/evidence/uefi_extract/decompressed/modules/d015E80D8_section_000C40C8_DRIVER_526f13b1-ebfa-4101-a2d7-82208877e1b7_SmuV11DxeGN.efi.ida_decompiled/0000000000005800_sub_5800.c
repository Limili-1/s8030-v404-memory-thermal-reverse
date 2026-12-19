__int64 sub_5800()
{
  __int64 result; // rax

  result = qword_A2F0;
  if ( qword_A2F0 == 0 )
  {
    sub_4FB0(qword_7250, &qword_A2F0);
    return qword_A2F0;
  }
  return result;
}
