bool sub_5F60()
{
  if ( (sub_4CF4(0xC001100A) & 1) == 0 )
    return false;
  if ( (sub_460() & 0x2000420) == 0x2000420 )
    return (sub_480() & 8) != 0;
  return false;
}
