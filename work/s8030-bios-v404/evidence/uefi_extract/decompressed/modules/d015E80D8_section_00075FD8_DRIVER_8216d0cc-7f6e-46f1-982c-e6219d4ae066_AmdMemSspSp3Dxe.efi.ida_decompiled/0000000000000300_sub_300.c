char *__fastcall sub_300(char *a1, char *a2, unsigned __int64 a3)
{
  char *result; // rax
  unsigned __int64 v5; // rcx
  char *v6; // rdi
  char *v7; // rsi

  result = a1;
  if ( a2 < a1 && &a2[a3 - 1] >= a1 )
  {
    v7 = &a2[a3 - 1];
    v6 = &a1[a3 - 1];
  }
  else
  {
    v5 = a3;
    a3 &= 7u;
    v5 >>= 3;
    qmemcpy(a1, a2, 8 * v5);
    v7 = &a2[8 * v5];
    v6 = &a1[8 * v5];
  }
  qmemcpy(v6, v7, a3);
  return result;
}
