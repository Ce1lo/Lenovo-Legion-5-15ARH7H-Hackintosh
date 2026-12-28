DefinitionBlock ("", "SSDT", 2, "LEGION", "NBCIBL", 0x00001000)
{
    External (_SB_.PCI0.GPP0.PEGP, DeviceObj)
    External (_SB_.PCI0.GPP0.PEGP.EDP0, DeviceObj)
    External (_SB_.PCI0.GPP0.PEGP.XNBC, MethodObj)    // 4 Arguments
    External (_SB_.PCI0.LPC0.EC0_, DeviceObj)
    External (_SB_.PCI0.LPC0.EC0_.VPC0, DeviceObj)
    External (_SB_.PCI0.LPC0.EC0_.XQ11, MethodObj)    // 0 Arguments
    External (_SB_.PCI0.LPC0.EC0_.XQ12, MethodObj)    // 0 Arguments
    External (\PANT, IntObj)
    External (\XOST, MethodObj)    // 0 Arguments
    External (\TPOS, IntObj)
    External (_SB_.PCI0.LPC0.EC0_.ECAV, IntObj)
    External (_SB_.PCI0.LPC0.EC0_.LFCM, MutexObj)
    External (_SB_.PCI0.LPC0.EC0_.OSTY, FieldUnitObj)

    Scope (\_SB.PCI0.GPP0.PEGP)
    {
        Method (NBCI, 4, Serialized)
        {
            If ((_OSI ("Darwin") && ((Arg1 == 0x0102) && (Arg2 == 0x14))))
            {
                If (((\PANT & One) || (\PANT & 0x40)))
                {
                    Return (Package (0x07)
                    {
                        0x8001A450,
                        0x0203,
                        Zero,
                        Zero,
                        0x05,
                        One,
                        Package (0x04)
                        {
                            0x03E8,
                            0x0A,
                            0x03E8,
                            Package (0x03)
                            {
                                0x0B,
                                Package (0x0B)
                                {
                                    0x0A, 0x14, 0x1E, 0x32, 0x50, 0x78, 0xB4,
                                    0x010E, 0x0186, 0x029E, 0x03E8
                                },
                                Package (0x0B)
                                {
                                    Zero, 0x64, 0xC8, 0x012C, 0x0190, 0x01F4,
                                    0x0258, 0x02BC, 0x0320, 0x0384, 0x03E8
                                }
                            }
                        }
                    })
                }
                Else
                {
                    Return (Package (0x07)
                    {
                        0x8001A450,
                        0x0200,
                        Zero,
                        Zero,
                        0x05,
                        One,
                        Package (0x04)
                        {
                            0x03E8,
                            0x0A,
                            0x03E8,
                            Package (0x03)
                            {
                                0x0B,
                                Package (0x0B)
                                {
                                    0x0A, 0x14, 0x1E, 0x32, 0x50, 0x78, 0xB4,
                                    0x010E, 0x0186, 0x029E, 0x03E8
                                },
                                Package (0x0B)
                                {
                                    Zero, 0x64, 0xC8, 0x012C, 0x0190, 0x01F4,
                                    0x0258, 0x02BC, 0x0320, 0x0384, 0x03E8
                                }
                            }
                        }
                    })
                }
            }

            Return (XNBC (Arg0, Arg1, Arg2, Arg3))
        }
    }

    Scope (\_SB.PCI0.LPC0.EC0)
    {
        Method (_Q11, 0, NotSerialized)  // Brightness Down
        {
            If (_OSI ("Darwin"))
            {
                Notify (\_SB.PCI0.GPP0.PEGP.EDP0, 0x87) // Device-Specific
                Notify (\_SB.PCI0.LPC0.EC0.VPC0, 0x80) // Status Change
            }
            Else
            {
                XQ11 ()
            }
        }

        Method (_Q12, 0, NotSerialized)  // Brightness Up
        {
            If (_OSI ("Darwin"))
            {
                Notify (\_SB.PCI0.GPP0.PEGP.EDP0, 0x86) // Device-Specific
                Notify (\_SB.PCI0.LPC0.EC0.VPC0, 0x80) // Status Change
            }
            Else
            {
                XQ12 ()
            }
        }
    }

    Method (OSTP, 0, NotSerialized)
    {
        Local0 = \XOST ()
        If (_OSI ("Darwin"))
        {
            \TPOS = 0x70
            If (\_SB.PCI0.LPC0.EC0.ECAV)
            {
                If ((Acquire (\_SB.PCI0.LPC0.EC0.LFCM, 0xA000) == Zero))
                {
                    \_SB.PCI0.LPC0.EC0.OSTY = 0x06
                    Release (\_SB.PCI0.LPC0.EC0.LFCM)
                }
            }
        }

        Return (Local0)
    }
}
