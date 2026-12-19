EFI_STATUS ModuleEntryPoint(EFI_HANDLE ImageHandle, EFI_SYSTEM_TABLE *SystemTable)
{
  signed __int64 v2; // rbx

  sub_4F0(ImageHandle, SystemTable);
  v2 = sub_6FC();
  if ( v2 < 0 )
  {
    if ( qword_A2D0 != 0 )
      (*(void (**)(void))(qword_A2A0 + 112))();
    if ( qword_A2D8 != 0 )
      (*(void (**)(void))(qword_A2A0 + 112))();
  }
  return v2;
}
