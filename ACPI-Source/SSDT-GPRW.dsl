DefinitionBlock ("", "SSDT", 2, "LEGION", "GPRWFix", 0x00000001)
{
    External (XPRW, MethodObj)

    Method (GPRW, 2, NotSerialized)
    {
        If (_OSI ("Darwin"))
        {
            // Suppress instant-wake from PCIe root ports (GPP0..7) and USB controllers (XHC0..4)
            If (((Arg0 == 0x02) || (Arg0 == 0x08) || (Arg0 == 0x0D) || (Arg0 == 0x0E) || (Arg0 == 0x0F) || (Arg0 == 0x19) || (Arg0 == 0x1A)))
            {
                Local0 = Package (0x02)
                {
                    Zero,
                    Zero
                }
                Local0 [Zero] = Arg0
                Return (Local0)
            }
        }

        Return (XPRW (Arg0, Arg1))
    }
}
