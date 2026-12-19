unsigned __int64 __fastcall sub_6F1C(unsigned int a1, __int64 a2)
{
  unsigned __int64 result; // rax

  result = a2 | __readmsr(a1);
  __writemsr(a1, result);
  return result;
}
