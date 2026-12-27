DefinitionBlock ("", "SSDT", 2, "LEGION", "S0IXDSM", 0x00001000)
{
    External (\_SB.PEP, DeviceObj)
    External (\_SB.PEP._DSM, MethodObj)
    External (\ZPTS, MethodObj)
    External (\ZWAK, MethodObj)

    Method (S0XD, 3, Serialized)
    {
        If (CondRefOf (\_SB.PEP._DSM))
        {
            \_SB.PEP._DSM (Arg0, Arg1, Arg2, Package (Zero) {})
        }
    }

    Method (_PTS, 1, NotSerialized)
    {
        If (_OSI ("Darwin") && (Arg0 == 0x03))
        {
            Local0 = ToUUID ("11e00d56-ce64-47ce-837b-1f898f9aa461")
            S0XD (Local0, Zero, 0x03)
            S0XD (Local0, Zero, 0x07)
        }

        ZPTS (Arg0)
        Return (Zero)
    }

    Method (_WAK, 1, NotSerialized)
    {
        If (_OSI ("Darwin") && (Arg0 == 0x03))
        {
            Local0 = ToUUID ("11e00d56-ce64-47ce-837b-1f898f9aa461")
            S0XD (Local0, Zero, 0x08)
            S0XD (Local0, Zero, 0x04)
        }

        Return (ZWAK (Arg0))
    }
}
