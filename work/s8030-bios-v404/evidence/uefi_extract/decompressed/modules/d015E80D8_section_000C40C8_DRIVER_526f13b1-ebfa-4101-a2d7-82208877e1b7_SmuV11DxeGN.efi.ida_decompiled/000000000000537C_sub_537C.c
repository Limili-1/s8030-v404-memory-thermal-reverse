__int64 sub_537C(unsigned __int16 a1, ...)
{
  __int64 v2; // rbx
  unsigned __int64 v4; // rdi
  __int64 v5; // rdx
  char *v6; // rcx
  unsigned __int64 v7; // [rsp+20h] [rbp-88h] BYREF
  char v8[120]; // [rsp+30h] [rbp-78h] BYREF
  va_list va; // [rsp+B8h] [rbp+10h] BYREF

  va_start(va, a1);
  if ( *(_BYTE *)qword_A2C8 == 1 && *(_BYTE *)(qword_A2C8 + 1) == 0 )
  {
    v2 = *(_QWORD *)(qword_A2C8 + 8);
    if ( v2 == 0 )
    {
      sub_4E28(0x4000000000000LL, aAmds3libTableA);
      return 7;
    }
    if ( (unsigned int)sub_5328() != 0 )
      return 7;
    sub_300(v8, 0x60u);
    v7 = 0;
    sub_51FC(a1, (__int64)va, (__int64)v8, &v7);
    v4 = v7;
    v5 = *(_QWORD *)(v2 + 40);
    if ( v5 + v7 + 2 > *(_QWORD *)(v2 + 32) )
    {
      sub_4E28(0x4000000000000LL, aNoEnoughSpaceF);
      return 7;
    }
    v6 = (char *)(v5 + *(_QWORD *)(qword_A2C8 + 8));
    if ( v7 != 0 && v6 != v8 )
      sub_340(v6, v8, v7);
    *(_QWORD *)(v2 + 40) += v4;
  }
  return 0;
}
