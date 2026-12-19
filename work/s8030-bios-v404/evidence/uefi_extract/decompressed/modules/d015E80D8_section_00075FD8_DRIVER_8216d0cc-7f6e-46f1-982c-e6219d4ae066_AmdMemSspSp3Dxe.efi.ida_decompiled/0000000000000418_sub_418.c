__int64 __fastcall sub_418(__int64 a1, __int64 a2)
{
  __int64 v2; // rax

  v2 = *(_QWORD *)(a2 + 96);
  qword_3B40 = a2;
  qword_3B48 = v2;
  (*(void (__fastcall **)(void *, _QWORD, __int64 *))(v2 + 320))(&unk_3010, 0, &qword_3B50);
  (*(void (__fastcall **)(void *, _QWORD, __int64 *))(qword_3B48 + 320))(&unk_3000, 0, &qword_3B70);
  (*(void (__fastcall **)(void *, _QWORD, void *))(qword_3B48 + 320))(&unk_2FE0, 0, &unk_3B60);
  (*(void (__fastcall **)(void *, _QWORD, void *))(qword_3B48 + 320))(&unk_3050, 0, &unk_3B58);
  (*(void (__fastcall **)(void *, _QWORD, void *))(qword_3B48 + 320))(&unk_2FF0, 0, &unk_3B68);
  return sub_1C78();
}
