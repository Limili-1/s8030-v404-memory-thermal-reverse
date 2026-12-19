char *__fastcall sub_1FF8(_QWORD *a1, char *a2, char a3, unsigned __int64 a4, char a5)
{
  unsigned __int8 v6; // al
  char *v8; // rax
  char *v9; // rbx

  *a2 = a3;
  v6 = (a4 + a5) & 0x7F;
  a2[1] = v6;
  v8 = (char *)sub_1F9C(a1, v6);
  v9 = v8;
  if ( a4 != 0 && v8 != a2 )
    sub_300(v8, a2, a4);
  return v9;
}
