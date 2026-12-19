char *__fastcall sub_340(char *a1, unsigned __int64 a2)
{
  memset(a1, 0, 8 * (a2 >> 3));
  memset(&a1[8 * (a2 >> 3)], 0, a2 & 7);
  return a1;
}
